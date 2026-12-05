// Hides both players in levels.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.hide-player");
static bool s_applied = false;

static void restore() {
    if (!s_applied) return;
    s_applied = false;
    if (auto pl = PlayLayer::get()) {
        for (auto player : { pl->m_player1, pl->m_player2 }) {
            if (player) player->setOpacity(255);
        }
    }
}

$execute {
    Registry::toggle("cosmetic.hide-player", "Hide Player", cat::Cosmetic)
        .desc("Makes the players invisible (trails and effects still show).")
        .onChange([](Hack& h) { if (!h.isActive()) restore(); });
}

class $modify(HidePlayerObject, PlayerObject) {
    void update(float dt) {
        PlayerObject::update(dt);
        if (!s_hack || !isLevelPlayer(this)) return;
        if (this->getOpacity() != 0) this->setOpacity(0);
        s_applied = true;
    }
};
