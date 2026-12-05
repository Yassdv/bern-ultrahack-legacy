// No explosion when the player dies.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-death-effect");

$execute {
    Registry::toggle("cosmetic.no-death-effect", "No Death Effect", cat::Cosmetic)
        .desc("Removes the death explosion.");
}

class $modify(NoDeathEffectPlayer, PlayerObject) {
    void playDeathEffect() {
        if (s_hack && isLevelPlayer(this)) return;
        PlayerObject::playDeathEffect();
    }
};
