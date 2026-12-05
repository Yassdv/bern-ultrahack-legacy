// Safe Mode rules: who may run, what counts as cheating, saved values kept in range.
#include "check.hpp"
#include <core/Rules.hpp>
#include <cmath>

using namespace bern;

static Hack toggle(std::string id, bool cheat, bool on) {
    Hack h;
    h.id = std::move(id);
    h.type = HackType::Toggle;
    h.isCheat = cheat;
    h.enabled = on;
    return h;
}

static rules::Ruleset standard() { return rules::builtins().at(0); }

TEST("cheats need Auto Safe Mode on and Disable Cheats off") {
    auto r = standard();
    CHECK(rules::cheatsPermitted(r, {}));
    CHECK(!rules::cheatsPermitted(r, { .disableCheats = true }));
    CHECK(!rules::cheatsPermitted(r, { .autoSafe = false }));
    rules::Ruleset legit{ .name = "Legit", .noCheats = true };
    CHECK(!rules::cheatsPermitted(legit, {}));
}

TEST("a cheat is blocked when cheats are not permitted") {
    auto r = standard();
    auto noclip = toggle("level.noclip", true, true);
    CHECK(rules::allowed(r, noclip, true));
    CHECK(!rules::allowed(r, noclip, false));
    CHECK(rules::isCheating(r, noclip, true));
    CHECK(!rules::isCheating(r, noclip, false)); // blocked, so it does nothing
}

TEST("a non-cheat is always allowed unless denied") {
    auto r = standard();
    auto glow = toggle("cosmetic.no-glow", false, true);
    CHECK(rules::allowed(r, glow, false));
    CHECK(!rules::isCheating(r, glow, true));
    r.deny.push_back("cosmetic.no-glow");
    CHECK(!rules::allowed(r, glow, true));
}

TEST("an allow list only limits cheats") {
    rules::Ruleset r{ .name = "Only speed", .allow = { "speedhack.speed" } };
    CHECK(!rules::allowed(r, toggle("level.noclip", true, true), true));
    CHECK(rules::allowed(r, toggle("speedhack.speed", true, true), true));
    CHECK(rules::allowed(r, toggle("cosmetic.no-glow", false, true), true));
}

TEST("a cheat option counts only when it differs from its default") {
    auto r = standard();
    Hack speed = toggle("speedhack.speed", false, true);
    HackBuilder(speed).floatOpt("speed", "Speed", 1.f, 0.1f, 10.f, "%.2fx", true);
    CHECK(!rules::isCheating(r, speed, true));
    speed.option("speed")->vNum = 2.f;
    CHECK(rules::isCheating(r, speed, true));
    CHECK(!rules::isCheating(r, speed, false));
    speed.enabled = false;
    CHECK(!rules::isCheating(r, speed, true));
}

TEST("Strict Legit forbids every cheat and the visual helpers") {
    auto list = rules::builtins();
    CHECK(list.size() == 3);
    auto const& strict = list.at(2);
    CHECK(strict.name == "Strict Legit");
    CHECK(strict.noCheats);
    CHECK(!rules::allowed(strict, toggle("level.show-hitboxes", false, true), true));
    CHECK(rules::allowed(strict, toggle("cosmetic.no-glow", false, true), true));
}

TEST("a ruleset file is read, bad fields ignored") {
    auto json = matjson::parse(R"({"name":"Mine","noCheats":true,"deny":["a",3,"b"],"allow":"x"})").unwrap();
    auto r = rules::parse(json, "file");
    CHECK(r.has_value());
    CHECK(r->name == "Mine");
    CHECK(r->noCheats);
    CHECK(r->deny.size() == 2);
    CHECK(r->allow.empty());
    CHECK(!r->builtin);
    CHECK(!rules::parse(matjson::parse("[1,2]").unwrap(), "file").has_value());
    CHECK(rules::parse(matjson::parse("{}").unwrap(), "file")->name == "file");
}

TEST("saved option values are brought back in range") {
    Hack h;
    HackBuilder b(h);
    b.comboOpt("mode", "Mode", { "a", "b", "c" }, 0)
        .intOpt("count", "Count", 3, 1, 10)
        .colorOpt("color", "Colour", 0xFFFFFF)
        .floatOpt("scale", "Scale", 1.f, 0.5f, 2.f);
    CHECK(rules::sanitize(*h.option("mode"), 7.f) == 2.f);
    CHECK(rules::sanitize(*h.option("mode"), -3.f) == 0.f);
    CHECK(rules::sanitize(*h.option("mode"), 1.4f) == 1.f);
    CHECK(rules::sanitize(*h.option("count"), 99.f) == 10.f);
    CHECK(rules::sanitize(*h.option("count"), 2.6f) == 3.f);
    CHECK(rules::sanitize(*h.option("color"), 1e9f) == static_cast<float>(0xFFFFFF));
    CHECK(rules::sanitize(*h.option("scale"), 5.f) == 2.f);
    CHECK(rules::sanitize(*h.option("scale"), NAN) == 1.f);
    CHECK(rules::sanitize(*h.option("scale"), INFINITY) == 1.f);
}
