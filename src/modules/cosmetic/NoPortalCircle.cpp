// Removes the circle effect when you go through a portal.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-portal-circle");

$execute {
    Registry::toggle("cosmetic.no-portal-circle", "No Portal Circle", cat::Cosmetic)
        .desc("Removes the circle effect when you go through a portal.");
}

class $modify(NoPortalCircleHook, PlayerObject) {
    void spawnPortalCircle(ccColor3B color, float startRadius) {
        if (s_hack && isLevelPlayer(this)) return;
        PlayerObject::spawnPortalCircle(color, startRadius);
    }
};
