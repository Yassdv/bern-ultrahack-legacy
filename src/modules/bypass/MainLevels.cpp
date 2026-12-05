// Main Levels: opens the official levels that need coins (local only).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GameLevelManager.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("bypass.main-levels");

$execute {
    Registry::toggle("bypass.main-levels", "Main Levels", cat::Bypass)
        .desc("Opens the official levels that need coins.");
}

class $modify(MainLevelsManager, GameLevelManager) {
    GJGameLevel* getMainLevel(int levelID, bool dontGetLevelString) {
        auto level = GameLevelManager::getMainLevel(levelID, dontGetLevelString);
        if (s_hack && level) level->m_requiredCoins = 0;
        return level;
    }
};
