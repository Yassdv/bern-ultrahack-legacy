// Practice Music: plays the level's song in practice mode, like GD's shop "music unlocker" item.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GameStatsManager.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.practice-music");
constexpr int PracticeMusicItem = 17;

$execute {
    Registry::toggle("level.practice-music", "Practice Music", cat::Level)
        .desc("Plays the level's own song in practice mode instead of the practice music.");
}

class $modify(PracticeMusicStats, GameStatsManager) {
    bool isItemUnlocked(UnlockType type, int id) {
        if (s_hack && type == UnlockType::GJItem && id == PracticeMusicItem) return true;
        return GameStatsManager::isItemUnlocked(type, id);
    }
};
