// Hides the swing copter fire.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-swing-fire");

$execute {
    Registry::toggle("cosmetic.no-swing-fire", "No Swing Fire", cat::Cosmetic)
        .desc("Hides the swing fire.");
}

class $modify(NoSwingFirePlayer, PlayerObject) {
    void updateSwingFire() {
        PlayerObject::updateSwingFire();
        if (!s_hack || !isLevelPlayer(this)) return;
        for (auto fire : { m_swingFireTop, m_swingFireMiddle, m_swingFireBottom }) {
            if (fire) fire->setVisible(false);
        }
    }
};
