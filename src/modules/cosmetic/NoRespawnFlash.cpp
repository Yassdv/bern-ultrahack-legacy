// Removes the effect when the player respawns.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-respawn-flash");

$execute {
    Registry::toggle("cosmetic.no-respawn-flash", "No Respawn Flash", cat::Cosmetic)
        .desc("Removes the effect when the player respawns.");
}

class $modify(NoRespawnFlashHook, PlayerObject) {
    void playSpawnEffect() {
        if (s_hack && isLevelPlayer(this)) return;
        PlayerObject::playSpawnEffect();
    }
};
