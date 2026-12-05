// Hides the regular player trail (the one from orbs and pads).
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-trail");
static bool s_applied = false;

static void restore() {
    if (!s_applied) return;
    s_applied = false;
    if (auto pl = PlayLayer::get()) {
        for (auto player : { pl->m_player1, pl->m_player2 }) {
            if (player && player->m_regularTrail) player->m_regularTrail->setVisible(true);
        }
    }
}

$execute {
    Registry::toggle("cosmetic.no-trail", "No Trail", cat::Cosmetic)
        .desc("Hides the player trail.")
        .onChange([](Hack& h) { if (!h.isActive()) restore(); });
}

class $modify(NoTrailPlayer, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);
        if (!s_hack || !isLevelPlayer(this) || !m_regularTrail) return;
        m_regularTrail->setVisible(false);
        s_applied = true;
    }
};
