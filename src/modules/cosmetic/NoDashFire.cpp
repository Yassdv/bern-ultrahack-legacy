// Hides the fire behind the player while dashing.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-dash-fire");

$execute {
    Registry::toggle("cosmetic.no-dash-fire", "No Dash Fire", cat::Cosmetic)
        .desc("Hides the dash orb fire.");
}

class $modify(NoDashFirePlayer, PlayerObject) {
    void hideFire() {
        if (s_hack && m_dashFireSprite && isLevelPlayer(this)) m_dashFireSprite->setVisible(false);
    }

    void updateDashArt() {
        PlayerObject::updateDashArt();
        hideFire();
    }

    void updateDashAnimation() {
        PlayerObject::updateDashAnimation();
        hideFire();
    }
};
