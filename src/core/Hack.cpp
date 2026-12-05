// Hack and option data, and the builder modules use to describe them (no game code here).
#include "Hack.hpp"

namespace bern {
    // ---- Option / Hack ----

    bool Option::isDefault() const {
        switch (type) {
            case OptionType::Toggle: return vBool == defBool;
            case OptionType::Text: return vText == defText;
            default: return vNum == defNum;
        }
    }

    bool Hack::isOn() const {
        switch (type) {
            case HackType::Toggle: return enabled;
            case HackType::Value: return value != defValue;
            default: return false;
        }
    }

    Option* Hack::option(std::string_view key) {
        for (auto& o : options) {
            if (o.key == key) return &o;
        }
        return nullptr;
    }

    bool Hack::optBool(std::string_view key) {
        auto o = option(key);
        return o && o->vBool;
    }

    float Hack::optNum(std::string_view key) {
        auto o = option(key);
        return o ? o->vNum : 0.f;
    }

    std::string const& Hack::optText(std::string_view key) {
        static std::string empty;
        auto o = option(key);
        return o ? o->vText : empty;
    }

    // ---- Builder ----

    static Option& pushOpt(Hack& h, std::string key, std::string name, OptionType type) {
        auto& o = h.options.emplace_back();
        o.key = std::move(key);
        o.name = std::move(name);
        o.type = type;
        return o;
    }

    HackBuilder& HackBuilder::toggleOpt(std::string key, std::string name, bool def, bool cheat) {
        auto& o = pushOpt(m_hack, std::move(key), std::move(name), OptionType::Toggle);
        o.defBool = o.vBool = def;
        o.isCheat = cheat;
        return *this;
    }

    HackBuilder& HackBuilder::floatOpt(
        std::string key, std::string name, float def, float min, float max, const char* fmt, bool cheat) {
        auto& o = pushOpt(m_hack, std::move(key), std::move(name), OptionType::Float);
        o.defNum = o.vNum = def;
        o.min = min;
        o.max = max;
        o.format = fmt;
        o.isCheat = cheat;
        return *this;
    }

    HackBuilder& HackBuilder::intOpt(std::string key, std::string name, int def, int min, int max, bool cheat) {
        auto& o = pushOpt(m_hack, std::move(key), std::move(name), OptionType::Int);
        o.defNum = o.vNum = static_cast<float>(def);
        o.min = static_cast<float>(min);
        o.max = static_cast<float>(max);
        o.format = "%d";
        o.isCheat = cheat;
        return *this;
    }

    HackBuilder& HackBuilder::comboOpt(std::string key, std::string name, std::vector<std::string> choices, int def) {
        auto& o = pushOpt(m_hack, std::move(key), std::move(name), OptionType::Combo);
        o.choices = std::move(choices);
        o.defNum = o.vNum = static_cast<float>(def);
        return *this;
    }

    HackBuilder& HackBuilder::textOpt(std::string key, std::string name, std::string def) {
        auto& o = pushOpt(m_hack, std::move(key), std::move(name), OptionType::Text);
        o.defText = o.vText = std::move(def);
        return *this;
    }

    HackBuilder& HackBuilder::colorOpt(std::string key, std::string name, uint32_t defRGB) {
        auto& o = pushOpt(m_hack, std::move(key), std::move(name), OptionType::Color);
        o.defNum = o.vNum = static_cast<float>(defRGB & 0xFFFFFF); // 24 bits fit a float exactly
        return *this;
    }
}
