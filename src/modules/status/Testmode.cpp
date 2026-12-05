// Shows "Testmode" when playing from a start position, and "Practice" in practice mode.
#include "Status.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("status.testmode");

$execute {
    status::addItem("status.testmode", "Testmode", 94, status::TopRight, "{}", [](PlayLayer* pl) -> std::string {
        if (pl->m_isTestMode) return "Testmode";
        if (pl->m_isPracticeMode && s_hack->optBool("practice")) return "Practice";
        return "";
    })
        .desc("Shows when the attempt started from a start position (progress is not saved).")
        .toggleOpt("practice", "Also show practice mode", true);
}
