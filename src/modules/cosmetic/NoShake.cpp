// Removes every camera shake.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_noShake("cosmetic.no-shake");

$execute {
    Registry::toggle("cosmetic.no-shake", "No Shake", cat::Cosmetic)
        .desc("Removes every camera shake (shake triggers and the end of the level).");
}

class $modify(NoShakeBGL, GJBaseGameLayer) {
    void shakeCamera(float duration, float strength, float interval) {
        if (s_noShake && isPlayLayer(this)) return;
        GJBaseGameLayer::shakeCamera(duration, strength, interval);
    }
};
