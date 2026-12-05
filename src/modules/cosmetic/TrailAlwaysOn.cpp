// Keeps the regular trail on all the time, like holding an orb forever.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.trail-always-on");
static bool s_applied = false;

$execute {
    Registry::toggle("cosmetic.trail-always-on", "Trail Always On", cat::Cosmetic)
        .desc("The player trail is always visible.")
        .onChange([](Hack& h) {
            if (h.isActive() || !s_applied) return;
            s_applied = false;
            if (auto pl = PlayLayer::get()) {
                for (auto player : { pl->m_player1, pl->m_player2 }) {
                    if (player) player->m_alwaysShowStreak = false;
                }
            }
        });
}

class $modify(TrailAlwaysOnPlayer, PlayerObject) {
    void update(float dt) {
        if (s_hack && isLevelPlayer(this)) {
            m_alwaysShowStreak = true;
            s_applied = true;
        }
        PlayerObject::update(dt);
    }
};
