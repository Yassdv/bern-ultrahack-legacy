// Hides the wave trail.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-wave-trail");
static bool s_applied = false;

static void restore() {
    if (!s_applied) return;
    s_applied = false;
    if (auto pl = PlayLayer::get()) {
        for (auto player : { pl->m_player1, pl->m_player2 }) {
            if (player && player->m_waveTrail) player->m_waveTrail->setVisible(true);
        }
    }
}

$execute {
    Registry::toggle("cosmetic.no-wave-trail", "No Wave Trail", cat::Cosmetic)
        .desc("Hides the wave trail.")
        .onChange([](Hack& h) { if (!h.isActive()) restore(); });
}

class $modify(NoWaveTrailPlayer, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);
        if (!s_hack || !isLevelPlayer(this) || !m_waveTrail) return;
        m_waveTrail->setVisible(false);
        s_applied = true;
    }
};
