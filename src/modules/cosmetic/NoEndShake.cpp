// Removes only the camera shake at the end of a level.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-end-shake");

$execute {
    Registry::toggle("cosmetic.no-end-shake", "No End Shake", cat::Cosmetic)
        .desc("Removes the camera shake when you finish a level.");
}

class $modify(NoEndShakeBGL, GJBaseGameLayer) {
    void shakeCamera(float duration, float strength, float interval) {
        if (s_hack && isPlayLayer(this) && m_levelEndAnimationStarted) return;
        GJBaseGameLayer::shakeCamera(duration, strength, interval);
    }
};
