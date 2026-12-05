// Compact Lists: smaller level rows (search results, saved levels, My Levels), so more fit on screen.
// Uses GD's own compact level row (the one level lists use) and only changes the row height:
// the list type is never changed (swapping it made GD build the wrong kind of row and crash).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/CustomListView.hpp>
#include <Geode/modify/LevelCell.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.compact-lists");
static bool s_loading = false; // a compact list is filling its rows

$execute {
    Registry::toggle("universal.compact-lists", "Compact Lists", cat::Universal)
        .desc("Smaller rows in level lists: search, saved levels and My Levels.")
        .floatOpt("height", "Row height", 50.f, 40.f, 90.f, "%.0f");
}

static bool compact(BoomListType type) {
    return s_hack && (type == BoomListType::Level || type == BoomListType::Level2);
}

class $modify(CompactListView, CustomListView) {
    static float getCellHeight(BoomListType type) {
        if (compact(type)) return s_hack->optNum("height");
        return CustomListView::getCellHeight(type);
    }

    void loadCell(TableViewCell* cell, int index) {
        s_loading = compact(m_type);
        CustomListView::loadCell(cell, index);
        s_loading = false;
    }
};

class $modify(CompactLevelCell, LevelCell) {
    void loadFromLevel(GJGameLevel* level) {
        if (s_loading) m_compactView = true;
        LevelCell::loadFromLevel(level);
    }

    // the compact row has no "view" button: clicking opens the level like the normal row does
    void onClick(CCObject* sender) {
        if (m_compactView && s_hack && m_level && m_level->m_levelType == GJLevelType::Editor) {
            CCDirector::get()->replaceScene(CCTransitionFade::create(0.5f, EditLevelLayer::scene(m_level)));
            return;
        }
        LevelCell::onClick(sender);
    }
};
