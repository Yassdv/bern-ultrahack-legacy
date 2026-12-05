// Current gamemode of player 1 (Cube, Ship, Ball...).
#include "Status.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    status::addItem("status.gamemode", "Gamemode", 45, status::TopLeft, "{}", [](PlayLayer* pl) -> std::string {
        auto p = pl->m_player1;
        if (!p) return "";
        const char* mode = p->m_isShip ? "Ship" : p->m_isBall ? "Ball" : p->m_isBird ? "UFO" : p->m_isDart ? "Wave"
            : p->m_isRobot ? "Robot" : p->m_isSpider ? "Spider" : p->m_isSwing ? "Swing" : "Cube";
        return mode;
    }).desc("Current gamemode of player 1.");
}
