// Shows the game speed and physics rate when they differ from vanilla.
#include "Status.hpp"
#include <core/SafeMode.hpp>
#include <modules/replay/Replay.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    status::addItem("status.speed", "Speed / TPS", 15, status::TopLeft, "{}", [](PlayLayer*) -> std::string {
        std::string out;
        auto speed = Registry::find("speedhack.speed");
        if (speed && speed->isActive() && safe::cheatsPermitted() && speed->optNum("speed") != 1.f) {
            out = fmt::format("Speed {:.2f}x", speed->optNum("speed"));
        }
        float tps = replay::tickRate();
        if (tps != 240.f) out += fmt::format("{}{:.0f} TPS", out.empty() ? "" : "  ", tps);
        return out;
    }).desc("Shows the Speedhack speed and the physics TPS when they are not the default ones.");
}
