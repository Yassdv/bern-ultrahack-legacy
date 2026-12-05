// Time spent in the current attempt (game time, follows the level's own clock).
#include "Status.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("status.level-time");

$execute {
    status::addItem("status.level-time", "Level Time", 60, status::TopLeft, "Time: {}", [](PlayLayer* pl) {
        return status::formatTime(pl->m_gameState.m_levelTime, s_hack->optBool("millis"));
    })
        .desc("Time since the start of the attempt.")
        .toggleOpt("millis", "Milliseconds", true);
}
