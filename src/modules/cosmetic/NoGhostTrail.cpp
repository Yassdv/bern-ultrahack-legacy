// Disables the ghost trail from ghost triggers.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-ghost-trail");

$execute {
    Registry::toggle("cosmetic.no-ghost-trail", "No Ghost Trail", cat::Cosmetic)
        .desc("Ignores ghost trail triggers.");
}

class $modify(NoGhostTrailPlayer, PlayerObject) {
    void toggleGhostEffect(GhostType type) {
        if (s_hack && isLevelPlayer(this)) type = GhostType::Disabled;
        PlayerObject::toggleGhostEffect(type);
    }
};
