// Attempt counter: this session, or every attempt ever made on the level.
#include "Status.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("status.attempts");

$execute {
    status::addItem("status.attempts", "Attempts", 30, status::TopLeft, "Attempt {}", [](PlayLayer* pl) {
        int count = s_hack->optBool("total") && pl->m_level ? pl->m_level->m_attempts.value() : pl->m_attempts;
        return fmt::format("{}", count);
    })
        .desc("Attempts in this session.")
        .toggleOpt("total", "Count every attempt on the level", false);
}
