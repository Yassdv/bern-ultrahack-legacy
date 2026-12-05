// Restart Level: restarts the current level from the beginning.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    Registry::button("utility.restart", "Restart Level", cat::Utility, [] {
        if (auto pl = PlayLayer::get()) pl->resetLevelFromStart();
    }).desc("Restarts the level from the start (also clears practice checkpoints).");
}
