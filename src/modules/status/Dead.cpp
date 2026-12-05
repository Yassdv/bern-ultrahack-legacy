// Shows "Dead" while the player is dead.
#include "Status.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("status.dead");

$execute {
    status::addItem("status.dead", "Dead", 93, status::TopRight, "{}", [](PlayLayer* pl) -> std::string {
        bool dead = pl->m_player1 && pl->m_player1->m_isDead;
        if (dead) return "Dead";
        return s_hack->optBool("alive") ? "Alive" : "";
    })
        .desc("Shows when the player is dead.")
        .toggleOpt("alive", "Also show \"Alive\"", false);
}
