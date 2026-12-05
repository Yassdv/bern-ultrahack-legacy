// Time since the game was started.
#include "Status.hpp"

#include <Geode/Geode.hpp>
#include <chrono>

using namespace geode::prelude;
using namespace bern;

static auto const s_start = std::chrono::steady_clock::now();

$execute {
    status::addItem("status.session-time", "Session Time", 70, status::TopLeft, "Session: {}", [](PlayLayer*) {
        auto elapsed = std::chrono::duration<double>(std::chrono::steady_clock::now() - s_start).count();
        return status::formatTime(elapsed, false);
    }).desc("Time since you launched the game.");
}
