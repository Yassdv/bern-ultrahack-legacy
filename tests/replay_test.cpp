// Replay data and the .gdr / .json formats.
#include "check.hpp"
#include <modules/replay/Replay.hpp>
#include <string>

using namespace bern::replay;

static Replay sample() {
    Replay r;
    r.levelName = "Bloodbath";
    r.levelId = 10565740;
    r.framerate = 360.f;
    r.seed = -1234567890123;
    r.duration = 92.5f;
    r.add({ 0, 1, false, true });
    r.add({ 70000, 2, true, false });
    r.add({ 4294967295u, 3, false, true });
    return r;
}

static bool same(Replay const& a, Replay const& b) {
    if (a.levelName != b.levelName || a.levelId != b.levelId || a.framerate != b.framerate || a.seed != b.seed
        || a.duration != b.duration || a.inputs.size() != b.inputs.size())
        return false;
    for (size_t i = 0; i < a.inputs.size(); ++i) {
        auto const& x = a.inputs.at(i);
        auto const& y = b.inputs.at(i);
        if (x.frame != y.frame || x.button != y.button || x.player2 != y.player2 || x.down != y.down) return false;
    }
    return true;
}

static std::vector<uint8_t> bytes(std::string const& s) { return { s.begin(), s.end() }; }

TEST("inputs stay sorted, same-frame order kept") {
    Replay r;
    r.add({ 10, 1, false, true });
    r.add({ 5, 1, false, true });
    r.add({ 10, 1, false, false });
    r.addFirst({ 10, 2, false, true });
    CHECK(r.inputs.size() == 4);
    CHECK(r.inputs.at(0).frame == 5);
    CHECK(r.inputs.at(1).button == 2); // addFirst goes before the frame's inputs
    CHECK(r.inputs.at(2).down);        // add keeps arrival order
    CHECK(!r.inputs.at(3).down);
    CHECK(r.lastFrame() == 10);
    r.trimAfter(5);
    CHECK(r.inputs.size() == 1);
    r.clear();
    CHECK(r.inputs.empty() && r.lastFrame() == 0);
}

TEST(".gdr round trip keeps every field") {
    auto r = sample();
    auto parsed = parse(toGdr(r));
    CHECK(parsed.isOk());
    if (parsed.isOk()) CHECK(same(r, parsed.unwrap()));
}

TEST("small and negative seeds survive .gdr") {
    for (int64_t seed : { 0LL, 5LL, 127LL, 128LL, -1LL, -32LL, -33LL, 70000LL }) {
        auto r = sample();
        r.seed = seed;
        auto parsed = parse(toGdr(r));
        CHECK(parsed.isOk() && parsed.unwrap().seed == seed);
    }
}

TEST(".json round trip keeps every field") {
    auto r = sample();
    auto parsed = parse(bytes(toJsonText(r)));
    CHECK(parsed.isOk());
    if (parsed.isOk()) CHECK(same(r, parsed.unwrap()));
}

TEST("JSON with a byte order mark or leading spaces is read") {
    auto text = "\xEF\xBB\xBF  \n" + toJsonText(sample());
    CHECK(parse(bytes(text)).isOk());
}

TEST("bad files are refused, never crash") {
    CHECK(parse({}).isErr());
    CHECK(parse(bytes("   ")).isErr());
    CHECK(parse(bytes("{not json")).isErr());
    CHECK(parse(bytes("[1,2,3]")).isErr()); // valid msgpack-ish garbage, not a replay
    auto gdr = toGdr(sample());
    gdr.resize(gdr.size() / 2);
    CHECK(parse(gdr).isErr());
    // 100 nested arrays: past the depth limit
    std::vector<uint8_t> deep(100, 0x91);
    deep.push_back(0xc0);
    CHECK(parse(deep).isErr());
    // a huge declared string length with no data behind it
    CHECK(parse({ 0xdb, 0xff, 0xff, 0xff, 0xff }).isErr());
}

TEST("loaded inputs are sorted and buttons clamped") {
    auto text = R"({"inputs":[{"frame":9,"btn":7,"down":true},{"frame":2,"btn":0}],"framerate":-5})";
    auto parsed = parse(bytes(text));
    CHECK(parsed.isOk());
    if (!parsed.isOk()) return;
    auto r = parsed.unwrap();
    CHECK(r.inputs.size() == 2);
    CHECK(r.inputs.at(0).frame == 2);
    CHECK(r.inputs.at(0).button == 1);
    CHECK(r.inputs.at(1).button == 3);
    CHECK(r.framerate == 240.f); // nonsense rate falls back to GD's
}
