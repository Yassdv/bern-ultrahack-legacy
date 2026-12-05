// Level name, creator and ID.
#include "Status.hpp"

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("status.level-info");

$execute {
    status::addItem("status.level-info", "Level Info", 5, status::BottomLeft, "{}", [](PlayLayer* pl) -> std::string {
        auto level = pl->m_level;
        if (!level) return "";
        std::string out = level->m_levelName;
        if (s_hack->optBool("creator") && !std::string(level->m_creatorName).empty()) {
            out += fmt::format(" by {}", std::string(level->m_creatorName));
        }
        int id = level->m_levelID.value();
        if (s_hack->optBool("id") && id > 0) out += fmt::format(" ({})", id);
        return out;
    })
        .desc("Name, creator and ID of the level.")
        .toggleOpt("creator", "Show creator", true)
        .toggleOpt("id", "Show ID", true);
}
