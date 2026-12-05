// Current progress in the level, with configurable decimals.
#include "Status.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("status.percentage");

$execute {
    status::addItem("status.percentage", "Percentage", 50, status::TopLeft, "{}%", [](PlayLayer* pl) {
        int decimals = static_cast<int>(s_hack->optNum("decimals"));
        return fmt::format("{:.{}f}", pl->getCurrentPercent(), decimals);
    })
        .desc("Progress in the level.")
        .intOpt("decimals", "Decimals", 2, 0, 5);
}
