// Restart Game: saves and relaunches Geometry Dash.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    Registry::button("utility.restart-game", "Restart Game", cat::Utility, [] {
        createQuickPopup("Restart Game", "Save and restart Geometry Dash?", "Cancel", "Restart", [](auto, bool yes) {
            if (yes) utils::game::restart(true);
        });
    }).desc("Saves your progress and relaunches the game (asks first).");
}
