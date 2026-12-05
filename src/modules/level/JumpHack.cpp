// Jump Hack: jump again in mid-air.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.jump-hack");

$execute {
    Registry::toggle("level.jump-hack", "Jump Hack", cat::Level).cheat()
        .desc("Lets you jump while in the air. Turns Safe Mode on.");
}

class $modify(JumpHackPlayer, PlayerObject) {
    bool pushButton(PlayerButton button) {
        if (s_hack && button == PlayerButton::Jump && isLevelPlayer(this)) m_isOnGround = true;
        return PlayerObject::pushButton(button);
    }
};
