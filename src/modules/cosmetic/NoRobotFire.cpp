// Hides the fire under the robot when it jumps.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-robot-fire");

$execute {
    Registry::toggle("cosmetic.no-robot-fire", "No Robot Fire", cat::Cosmetic)
        .desc("Hides the robot jump fire.");
}

class $modify(NoRobotFirePlayer, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);
        if (!s_hack || !isLevelPlayer(this)) return;
        if (m_robotFire) m_robotFire->setVisible(false);
        if (m_robotBurstParticles) m_robotBurstParticles->setVisible(false);
    }
};
