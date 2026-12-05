// Force Ice: every surface is slippery like ice (platformer movement).
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.force-ice");

$execute {
    Registry::toggle("level.force-ice", "Force Ice", cat::Level).cheat()
        .desc("Every block behaves like ice. Turns Safe Mode on.");
}

class $modify(ForceIceLayer, GJBaseGameLayer) {
    int checkCollisions(PlayerObject* player, float dt, bool ignoreDamage) {
        int ret = GJBaseGameLayer::checkCollisions(player, dt, ignoreDamage);
        if (s_hack && player && isPlayLayer(this)) player->m_isOnIce = true;
        return ret;
    }
};
