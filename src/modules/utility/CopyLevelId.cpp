// Copy Level ID: puts the ID of the current level (in game or on its page) in the clipboard.
#include "LevelButtons.hpp"
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    Registry::button("utility.copy-level-id", "Copy Level ID", cat::Utility, [] {
        auto level = currentLevel();
        int id = level ? level->m_levelID.value() : 0;
        if (id <= 0) {
            Notification::create("No online level open", NotificationIcon::Warning)->show();
            return;
        }
        utils::clipboard::write(std::to_string(id));
        Notification::create(fmt::format("Copied {}", id), NotificationIcon::Success)->show();
    }).desc("Copies the ID of the level you're playing or looking at.");
}
