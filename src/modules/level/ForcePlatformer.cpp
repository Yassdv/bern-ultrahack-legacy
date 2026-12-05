// Force Platformer: plays any level in platformer mode (left / right controls).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.force-platformer");

$execute {
    Registry::toggle("level.force-platformer", "Force Platformer", cat::Level).cheat()
        .desc("Turns any level into a platformer level. Turns Safe Mode on. Re-enter the level to apply.");
}

class $modify(ForcePlatformerPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        if (!s_hack || m_isPlatformer) return true;
        m_isPlatformer = true;
        if (m_levelSettings) m_levelSettings->m_platformerMode = true;
        for (auto player : { m_player1, m_player2 }) {
            if (player) player->togglePlatformerMode(true);
        }
        if (m_uiLayer) m_uiLayer->togglePlatformerMode(true);
        return true;
    }
};
