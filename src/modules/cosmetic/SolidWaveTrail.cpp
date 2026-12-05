// Draws the wave trail with normal blending instead of the glowing additive look.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.solid-wave-trail");
static std::optional<ccBlendFunc> s_original; // GD's blend, remembered so we can put it back

static void restore() {
    if (!s_original) return;
    if (auto pl = PlayLayer::get()) {
        for (auto player : { pl->m_player1, pl->m_player2 }) {
            if (player && player->m_waveTrail) player->m_waveTrail->setBlendFunc(*s_original);
        }
    }
    s_original.reset();
}

$execute {
    Registry::toggle("cosmetic.solid-wave-trail", "Solid Wave Trail", cat::Cosmetic)
        .desc("Makes the wave trail solid instead of see-through.")
        .onChange([](Hack& h) { if (!h.isActive()) restore(); });
}

class $modify(SolidWaveTrailPlayer, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);
        if (!s_hack || !m_waveTrail || !isLevelPlayer(this)) return;
        auto current = m_waveTrail->getBlendFunc();
        if (current.src == GL_SRC_ALPHA && current.dst == GL_ONE_MINUS_SRC_ALPHA) return;
        if (!s_original) s_original = current;
        m_waveTrail->setBlendFunc({ GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA });
    }
};
