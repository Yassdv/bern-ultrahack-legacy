// Frame Stepper: freezes the level; "Step Frame" advances it by one physics tick.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <algorithm>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.frame-stepper");
static int s_pending = 0;

$execute {
    Registry::toggle("level.frame-stepper", "Frame Stepper", cat::Level).cheat()
        .desc("Freezes the level. Use \"Step Frame\" (bind it to a key) to advance one tick. Turns Safe Mode on.");
    Registry::button("level.frame-step", "Step Frame", cat::Level, [] { if (s_hack) s_pending = std::min(s_pending + 1, 240); })
        .desc("Advances the level by one physics tick while Frame Stepper is on.");
}

class $modify(FrameStepLayer, GJBaseGameLayer) {
    void update(float dt) {
        if (!s_hack || !isPlayLayer(this)) {
            s_pending = 0; // presses made while the stepper is off don't pile up
            return GJBaseGameLayer::update(dt);
        }
        if (s_pending <= 0) return;
        --s_pending;
        GJBaseGameLayer::update(1.f / 240.f);
    }
};
