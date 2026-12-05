// Player 1 position in the level.
#include "Status.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    status::addItem("status.position", "Position", 91, status::TopRight, "X {}", [](PlayLayer* pl) -> std::string {
        if (!pl->m_player1) return "";
        auto pos = pl->m_player1->getPosition();
        return fmt::format("{:.2f} Y {:.2f}", pos.x, pos.y);
    }).desc("X and Y position of player 1.");
}
