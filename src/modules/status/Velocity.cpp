// Player 1 vertical velocity.
#include "Status.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    status::addItem("status.velocity", "Velocity", 92, status::TopRight, "Vel {}", [](PlayLayer* pl) -> std::string {
        if (!pl->m_player1) return "";
        return fmt::format("{:.3f}", pl->m_player1->m_yVelocity);
    }).desc("Vertical speed of player 1.");
}
