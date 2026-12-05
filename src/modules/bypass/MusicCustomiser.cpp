// Music Customiser: unlocks the menu music customiser normally bought in the shop (local only).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("bypass.music-customiser");

$execute {
    Registry::toggle("bypass.music-customiser", "Music Customiser", cat::Bypass)
        .desc("Unlocks the menu music customiser (normally bought in the shop).");
}

class $modify(MusicCustomiserStats, GameStatsManager) {
    bool isItemUnlocked(UnlockType type, int id) {
        if (s_hack && type == UnlockType::GJItem && id == 16) return true;
        return GameStatsManager::isItemUnlocked(type, id);
    }
};
