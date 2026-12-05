// Crash Game: crashes the game on purpose (to test crash logs or other mods). Asks first.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    Registry::button("utility.crash", "Crash Game", cat::Utility, [] {
        createQuickPopup("Crash Game", "The game will <cr>crash</c> right now. Unsaved progress is lost.",
            "Cancel", "Crash", [](FLAlertLayer*, bool crash) {
                if (!crash) return;
                log::warn("Crash Game: crashing on purpose");
                *static_cast<volatile int*>(nullptr) = 0;
            });
    }).desc("Crashes the game on purpose, after a confirmation.");
}
