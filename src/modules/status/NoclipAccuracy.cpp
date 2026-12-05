// Noclip Accuracy: % of the attempt spent without touching anything deadly (with Noclip on).
#include "Status.hpp"
#include <modules/level/Noclip.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_noclip("level.noclip");

$execute {
    status::addItem("status.noclip-accuracy", "Noclip Accuracy", 95, status::TopRight, "Accuracy: {}", [](PlayLayer*) -> std::string {
        if (!s_noclip) return "";
        return fmt::format("{:.2f}%", noclip::accuracy());
    }).desc("Shown while Noclip is on.");
}
