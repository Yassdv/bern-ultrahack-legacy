// Physics tick of the attempt (GD runs 240 ticks per second).
#include "Status.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    status::addItem("status.frame", "Frame Counter", 90, status::TopRight, "Frame {}", [](PlayLayer* pl) {
        return fmt::format("{}", pl->m_gameState.m_currentProgress);
    }).desc("Physics frame (tick) of the current attempt.");
}
