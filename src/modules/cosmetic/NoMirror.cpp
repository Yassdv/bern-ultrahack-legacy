// Ignores mirror portals.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-mirror");

$execute {
    Registry::toggle("cosmetic.no-mirror", "No Mirror", cat::Cosmetic)
        .desc("The screen never flips on mirror portals.");
}

class $modify(NoMirrorBGL, GJBaseGameLayer) {
    void toggleFlipped(bool flip, bool noEffects) {
        if (s_hack && isPlayLayer(this)) return;
        GJBaseGameLayer::toggleFlipped(flip, noEffects);
    }
};
