// Jump counter for this attempt, or every jump ever made on the level.
#include "Status.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("status.jumps");

$execute {
    status::addItem("status.jumps", "Jumps", 40, status::TopLeft, "Jumps: {}", [](PlayLayer* pl) {
        int count = s_hack->optBool("total") && pl->m_level ? pl->m_level->m_jumps.value() : pl->m_jumps;
        return fmt::format("{}", count);
    })
        .desc("Jumps in this attempt.")
        .toggleOpt("total", "Count every jump on the level", false);
}
