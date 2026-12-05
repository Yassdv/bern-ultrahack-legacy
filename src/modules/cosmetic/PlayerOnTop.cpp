// Draws the players above every object of the level.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_onTop("cosmetic.player-on-top");
static HackRef s_p1OnTop("cosmetic.player1-on-top");

$execute {
    Registry::toggle("cosmetic.player-on-top", "Player on Top", cat::Cosmetic)
        .desc("Players are drawn above every block and decoration.");
}

class $modify(PlayerOnTopPlayLayer, PlayLayer) {
    struct Fields {
        int defaultZ1 = 0;
        int defaultZ2 = 0;
        bool stored = false;
    };

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (!m_player1 || !m_player2) return;
        auto f = m_fields.operator->();
        if (!f->stored) {
            f->defaultZ1 = m_player1->getZOrder();
            f->defaultZ2 = m_player2->getZOrder();
            f->stored = true;
        }
        int z1 = f->defaultZ1, z2 = f->defaultZ2;
        if (s_onTop) {
            z1 = 100000;
            z2 = 100000;
        }
        // "Player 1 on Top" lives in its own file, it just needs player 1 above player 2
        if (s_p1OnTop) z1 = std::max(z1, z2 + 1);
        if (m_player1->getZOrder() != z1) m_player1->setZOrder(z1);
        if (m_player2->getZOrder() != z2) m_player2->setZOrder(z2);
    }
};
