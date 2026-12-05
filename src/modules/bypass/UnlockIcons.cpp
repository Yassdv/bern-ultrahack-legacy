// Unlock Icons: every icon, colour, trail and death effect can be picked.
// Nothing is written to your save: the game is only told they are unlocked while the hack is on.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("bypass.unlock-icons");

$execute {
    Registry::toggle("bypass.unlock-icons", "Unlock Icons", cat::Bypass)
        .desc("Every icon, colour, trail and death effect can be selected (only while the hack is on).");
}

class $modify(UnlockIconsManager, GameManager) {
    bool isIconUnlocked(int id, IconType type) {
        return s_hack || GameManager::isIconUnlocked(id, type);
    }

    bool isColorUnlocked(int id, UnlockType type) {
        return s_hack || GameManager::isColorUnlocked(id, type);
    }
};
