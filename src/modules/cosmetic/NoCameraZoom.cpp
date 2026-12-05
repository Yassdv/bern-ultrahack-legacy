// Ignores zoom triggers.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-camera-zoom");

$execute {
    Registry::toggle("cosmetic.no-camera-zoom", "No Camera Zoom", cat::Cosmetic)
        .desc("Ignores zoom triggers.");
}

class $modify(NoZoomBGL, GJBaseGameLayer) {
    void updateZoom(float zoom, float duration, int easing, float rate, int uniqueID, int controlID) {
        if (s_hack && isPlayLayer(this)) return;
        GJBaseGameLayer::updateZoom(zoom, duration, easing, rate, uniqueID, controlID);
    }
};
