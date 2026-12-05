// Freezes the level (triggers, moving objects) as soon as the player dies.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.stop-triggers-on-death");

$execute {
    Registry::toggle("cosmetic.stop-triggers-on-death", "Stop Triggers on Death", cat::Cosmetic)
        .desc("Everything freezes when you die, so you can see exactly what killed you.");
}

class $modify(StopOnDeathBGL, GJBaseGameLayer) {
    void update(float dt) {
        if (s_hack && isPlayLayer(this)) {
            bool dead = (m_player1 && m_player1->m_isDead) || (m_player2 && m_player2->m_isDead);
            if (dead) return;
        }
        GJBaseGameLayer::update(dt);
    }
};
