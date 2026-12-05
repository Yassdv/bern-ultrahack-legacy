// Removes the lightning flash on size and dual portals.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-portal-lightning");

$execute {
    Registry::toggle("cosmetic.no-portal-lightning", "No Portal Lightning", cat::Cosmetic)
        .desc("Removes the lightning flash on size and dual portals.");
}

class $modify(NoPortalLightningHook, GJBaseGameLayer) {
    void lightningFlash(CCPoint from, CCPoint to, ccColor3B color, float lineWidth, float duration, int displacement, bool flash, float opacity) {
        if (s_hack && isPlayLayer(this)) return;
        GJBaseGameLayer::lightningFlash(from, to, color, lineWidth, duration, displacement, flash, opacity);
    }
};
