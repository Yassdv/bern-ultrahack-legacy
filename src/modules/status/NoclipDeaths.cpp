// Noclip Deaths: how many times you would have died this attempt (with Noclip on).
#include "Status.hpp"
#include <modules/level/Noclip.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_noclip("level.noclip");

$execute {
    status::addItem("status.noclip-deaths", "Noclip Deaths", 96, status::TopRight, "Deaths: {}", [](PlayLayer*) -> std::string {
        if (!s_noclip) return "";
        return fmt::format("{}", noclip::deaths());
    }).desc("Shown while Noclip is on.");
}
