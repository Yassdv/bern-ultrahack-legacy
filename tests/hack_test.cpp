// Hack data and the builder.
#include "check.hpp"
#include <core/Hack.hpp>

using namespace bern;

TEST("isOn depends on the hack type") {
    Hack t;
    t.type = HackType::Toggle;
    CHECK(!t.isOn());
    t.enabled = true;
    CHECK(t.isOn());

    Hack v;
    v.type = HackType::Value;
    v.defValue = v.value = 1.f;
    CHECK(!v.isOn());
    v.value = 2.f;
    CHECK(v.isOn());

    Hack b;
    b.type = HackType::Button;
    b.enabled = true;
    CHECK(!b.isOn());
}

TEST("options start at their default and are found by key") {
    Hack h;
    HackBuilder(h)
        .toggleOpt("t", "T", true)
        .intOpt("i", "I", 5, 0, 10)
        .textOpt("x", "X", "hello")
        .colorOpt("c", "C", 0xAB123456);
    CHECK(h.optBool("t"));
    CHECK(h.optNum("i") == 5.f);
    CHECK(h.optText("x") == "hello");
    CHECK(h.optNum("c") == static_cast<float>(0x123456)); // only 24 bits kept
    CHECK(h.option("missing") == nullptr);
    CHECK(!h.optBool("missing"));
    CHECK(h.optText("missing").empty());
    for (auto& o : h.options) CHECK(o.isDefault());
    h.option("x")->vText = "bye";
    CHECK(!h.option("x")->isDefault());
}

TEST("builder flags") {
    Hack h;
    HackBuilder(h).cheat().def(true).desc("d");
    CHECK(h.isCheat);
    CHECK(h.enabled && h.defEnabled);
    CHECK(h.desc == "d");
}
