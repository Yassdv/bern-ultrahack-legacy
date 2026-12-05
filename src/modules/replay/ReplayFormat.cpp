// Replay data and its two file formats, GDR v1 (MessagePack) and JSON (no game code, unit tested).
#include "Replay.hpp"

#include <matjson.hpp>
#include <algorithm>
#include <cctype>
#include <cstring>

using geode::Err;
using geode::Ok;
using geode::Result;

namespace bern::replay {
    void Replay::clear() {
        inputs.clear();
        duration = 0.f;
    }

    void Replay::add(Input input) {
        auto it = std::upper_bound(
            inputs.begin(), inputs.end(), input.frame, [](uint32_t frame, Input const& i) { return frame < i.frame; });
        inputs.insert(it, input);
    }

    void Replay::addFirst(Input input) {
        auto it = std::lower_bound(
            inputs.begin(), inputs.end(), input.frame, [](Input const& i, uint32_t frame) { return i.frame < frame; });
        inputs.insert(it, input);
    }

    void Replay::trimAfter(uint32_t frame) {
        auto it = std::upper_bound(
            inputs.begin(), inputs.end(), frame, [](uint32_t f, Input const& i) { return f < i.frame; });
        inputs.erase(it, inputs.end());
    }

    uint32_t Replay::lastFrame() const { return inputs.empty() ? 0 : inputs.back().frame; }

    // ---- JSON <-> Replay ----

    static matjson::Value toJson(Replay const& r) {
        auto root = matjson::Value::object();
        root["gameVersion"] = 2.2081;
        root["version"] = 1.0;
        root["description"] = "";
        root["author"] = "";
        root["duration"] = static_cast<double>(r.duration);
        root["framerate"] = static_cast<double>(r.framerate);
        root["seed"] = r.seed;
        root["coins"] = 0;
        root["ldm"] = false;
        auto bot = matjson::Value::object();
        bot["name"] = "Bern Ultrahack";
        bot["version"] = 1;
        root["bot"] = bot;
        auto level = matjson::Value::object();
        level["id"] = static_cast<int64_t>(r.levelId);
        level["name"] = r.levelName;
        root["level"] = level;
        auto inputs = matjson::Value::array();
        for (auto const& i : r.inputs) {
            auto obj = matjson::Value::object();
            obj["frame"] = static_cast<int64_t>(i.frame);
            obj["btn"] = static_cast<int64_t>(i.button);
            obj["2p"] = i.player2;
            obj["down"] = i.down;
            inputs.push(obj);
        }
        root["inputs"] = inputs;
        return root;
    }

    static Result<Replay> fromJson(matjson::Value const& root) {
        if (!root.isObject() || !root["inputs"].isArray()) return Err("not a replay");
        Replay r;
        r.framerate = static_cast<float>(root["framerate"].asDouble().unwrapOr(240.0));
        if (r.framerate <= 0.f) r.framerate = 240.f;
        r.seed = root["seed"].asInt().unwrapOr(0);
        r.duration = static_cast<float>(root["duration"].asDouble().unwrapOr(0.0));
        r.levelId = static_cast<uint32_t>(root["level"]["id"].asInt().unwrapOr(0));
        r.levelName = root["level"]["name"].asString().unwrapOr("");
        for (auto const& obj : root["inputs"]) {
            Input i;
            i.frame = static_cast<uint32_t>(obj["frame"].asInt().unwrapOr(0));
            i.button = static_cast<uint8_t>(std::clamp<intmax_t>(obj["btn"].asInt().unwrapOr(1), 1, 3));
            i.player2 = obj["2p"].asBool().unwrapOr(false);
            i.down = obj["down"].asBool().unwrapOr(false);
            r.inputs.push_back(i);
        }
        std::stable_sort(
            r.inputs.begin(), r.inputs.end(), [](Input const& a, Input const& b) { return a.frame < b.frame; });
        return Ok(std::move(r));
    }

    // ---- minimal MessagePack (only what JSON can hold) ----

    using Bytes = std::vector<uint8_t>;

    static void putBE(Bytes& out, uint64_t v, int bytes) {
        for (int i = bytes - 1; i >= 0; --i) out.push_back(static_cast<uint8_t>(v >> (i * 8)));
    }

    static void putLength(Bytes& out, size_t n, uint8_t fix, uint8_t fixMax, uint8_t b8, uint8_t b16, uint8_t b32) {
        if (n <= fixMax) out.push_back(static_cast<uint8_t>(fix | n));
        else if (b8 && n <= 0xff) {
            out.push_back(b8);
            putBE(out, n, 1);
        } else if (n <= 0xffff) {
            out.push_back(b16);
            putBE(out, n, 2);
        } else {
            out.push_back(b32);
            putBE(out, n, 4);
        }
    }

    static void encode(matjson::Value const& v, Bytes& out) {
        switch (v.type()) {
            case matjson::Type::Null: out.push_back(0xc0); break;
            case matjson::Type::Bool: out.push_back(v.asBool().unwrapOr(false) ? 0xc3 : 0xc2); break;
            case matjson::Type::Number: {
                if (v.isExactlyDouble()) {
                    double d = v.asDouble().unwrapOr(0.0);
                    uint64_t bits;
                    std::memcpy(&bits, &d, 8);
                    out.push_back(0xcb);
                    putBE(out, bits, 8);
                    break;
                }
                int64_t n = v.asInt().unwrapOr(0);
                // fixints: 0..127 and -32..-1 are a single byte
                if (n >= -32 && n < 128) out.push_back(static_cast<uint8_t>(n));
                else if (n >= 0) {
                    if (n <= 0xff) {
                        out.push_back(0xcc);
                        putBE(out, n, 1);
                    } else if (n <= 0xffff) {
                        out.push_back(0xcd);
                        putBE(out, n, 2);
                    } else if (n <= 0xffffffffll) {
                        out.push_back(0xce);
                        putBE(out, n, 4);
                    } else {
                        out.push_back(0xcf);
                        putBE(out, n, 8);
                    }
                } else {
                    out.push_back(0xd3);
                    putBE(out, static_cast<uint64_t>(n), 8);
                }
                break;
            }
            case matjson::Type::String: {
                auto s = v.asString().unwrapOr("");
                putLength(out, s.size(), 0xa0, 31, 0xd9, 0xda, 0xdb);
                out.insert(out.end(), s.begin(), s.end());
                break;
            }
            case matjson::Type::Array:
                putLength(out, v.size(), 0x90, 15, 0, 0xdc, 0xdd);
                for (auto const& item : v) encode(item, out);
                break;
            case matjson::Type::Object:
                putLength(out, v.size(), 0x80, 15, 0, 0xde, 0xdf);
                for (auto const& item : v) {
                    auto key = item.getKey().value_or("");
                    putLength(out, key.size(), 0xa0, 31, 0xd9, 0xda, 0xdb);
                    out.insert(out.end(), key.begin(), key.end());
                    encode(item, out);
                }
                break;
        }
    }

    struct Reader {
        Bytes const& data;
        size_t pos = 0;
        bool failed = false;

        uint64_t be(int bytes) {
            if (pos + bytes > data.size()) {
                failed = true;
                return 0;
            }
            uint64_t v = 0;
            for (int i = 0; i < bytes; ++i) v = (v << 8) | data[pos++];
            return v;
        }

        std::string str(size_t n) {
            if (pos + n > data.size()) {
                failed = true;
                return "";
            }
            std::string s(data.begin() + pos, data.begin() + pos + n);
            pos += n;
            return s;
        }

        matjson::Value array(size_t n, int depth) {
            auto arr = matjson::Value::array();
            for (size_t i = 0; i < n && !failed; ++i) arr.push(value(depth + 1));
            return arr;
        }

        matjson::Value map(size_t n, int depth) {
            auto obj = matjson::Value::object();
            for (size_t i = 0; i < n && !failed; ++i) {
                auto key = value(depth + 1).asString().unwrapOr("");
                obj.set(key, value(depth + 1));
            }
            return obj;
        }

        matjson::Value value(int depth = 0) {
            if (depth > 32 || pos >= data.size()) {
                failed = true;
                return nullptr;
            }
            uint8_t b = data[pos++];
            if (b <= 0x7f) return static_cast<int64_t>(b);
            if (b >= 0xe0) return static_cast<int64_t>(static_cast<int8_t>(b));
            if ((b & 0xf0) == 0x80) return map(b & 0x0f, depth);
            if ((b & 0xf0) == 0x90) return array(b & 0x0f, depth);
            if ((b & 0xe0) == 0xa0) return str(b & 0x1f);
            switch (b) {
                case 0xc0: return nullptr;
                case 0xc2: return false;
                case 0xc3: return true;
                case 0xc4:
                case 0xc5:
                case 0xc6: { // binary: skip
                    auto n = be(1 << (b - 0xc4));
                    pos += n;
                    if (pos > data.size()) failed = true;
                    return nullptr;
                }
                case 0xca: {
                    auto bits = static_cast<uint32_t>(be(4));
                    float f;
                    std::memcpy(&f, &bits, 4);
                    return static_cast<double>(f);
                }
                case 0xcb: {
                    auto bits = be(8);
                    double d;
                    std::memcpy(&d, &bits, 8);
                    return d;
                }
                case 0xcc: return static_cast<int64_t>(be(1));
                case 0xcd: return static_cast<int64_t>(be(2));
                case 0xce: return static_cast<int64_t>(be(4));
                case 0xcf: return static_cast<int64_t>(be(8));
                case 0xd0: return static_cast<int64_t>(static_cast<int8_t>(be(1)));
                case 0xd1: return static_cast<int64_t>(static_cast<int16_t>(be(2)));
                case 0xd2: return static_cast<int64_t>(static_cast<int32_t>(be(4)));
                case 0xd3: return static_cast<int64_t>(be(8));
                case 0xd9: return str(be(1));
                case 0xda: return str(be(2));
                case 0xdb: return str(be(4));
                case 0xdc: return array(be(2), depth);
                case 0xdd: return array(be(4), depth);
                case 0xde: return map(be(2), depth);
                case 0xdf: return map(be(4), depth);
                default: failed = true; return nullptr;
            }
        }
    };

    std::string toJsonText(Replay const& replay) { return toJson(replay).dump(); }

    std::vector<uint8_t> toGdr(Replay const& replay) {
        Bytes bytes;
        encode(toJson(replay), bytes);
        return bytes;
    }

    Result<Replay> parse(std::vector<uint8_t> const& data) {
        // JSON may start with a byte order mark or spaces
        size_t first = 0;
        if (data.size() >= 3 && data[0] == 0xEF && data[1] == 0xBB && data[2] == 0xBF) first = 3;
        while (first < data.size() && std::isspace(data[first])) ++first;
        if (first >= data.size()) return Err("empty file");
        if (data[first] == '{') {
            auto json = matjson::parse(std::string(data.begin() + first, data.end()));
            if (!json.isOk()) return Err("invalid JSON");
            return fromJson(json.unwrap());
        }
        Reader reader{ data };
        auto value = reader.value();
        if (reader.failed) return Err("invalid .gdr file");
        return fromJson(value);
    }
}
