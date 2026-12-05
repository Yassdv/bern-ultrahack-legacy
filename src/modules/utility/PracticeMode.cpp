// Practice Mode: switches practice mode on or off in the current level.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    Registry::button("utility.practice", "Practice Mode", cat::Utility, [] {
        if (auto pl = PlayLayer::get()) pl->togglePracticeMode(!pl->m_isPracticeMode);
    }).desc("Enters or leaves practice mode.");
}
