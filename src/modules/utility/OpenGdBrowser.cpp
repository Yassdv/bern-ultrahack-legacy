// Open on GDBrowser: opens the current level's page on gdbrowser.com (stats, comments, leaderboard).
#include "LevelButtons.hpp"
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    Registry::button("utility.gdbrowser", "Open on GDBrowser", cat::Utility, [] {
        auto level = currentLevel();
        int id = level ? level->m_levelID.value() : 0;
        if (id <= 0) {
            Notification::create("No online level open", NotificationIcon::Warning)->show();
            return;
        }
        web::openLinkInBrowser(fmt::format("https://gdbrowser.com/{}", id));
    }).desc("Opens the level you're playing or looking at on gdbrowser.com.");
}
