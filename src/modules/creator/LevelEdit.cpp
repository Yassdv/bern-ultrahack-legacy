// Level Edit: opens any level (online or official) in the editor from the pause menu.
// Only local: the copy is yours, nothing is sent anywhere.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/LevelTools.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("creator.level-edit");

$execute {
    Registry::toggle("creator.level-edit", "Level Edit", cat::Creator)
        .desc("Adds the edit button to the pause menu of any level.");
}

// runs `fn` while the level pretends to be one of yours
template <typename F>
static void asEditorLevel(GJGameLevel* level, F&& fn) {
    if (!s_hack || !level) return fn();
    auto type = level->m_levelType;
    level->m_levelType = GJLevelType::Editor;
    fn();
    level->m_levelType = type;
}

static GJGameLevel* playLevel() {
    auto pl = PlayLayer::get();
    return pl ? pl->m_level : nullptr;
}

class $modify(LevelEditPause, PauseLayer) {
    void customSetup() {
        asEditorLevel(playLevel(), [this] { PauseLayer::customSetup(); });
    }

    void onEdit(CCObject* sender) {
        asEditorLevel(playLevel(), [&] { PauseLayer::onEdit(sender); });
    }
};

// since 2.207 the editor opens other people's levels read-only
class $modify(LevelEditEditorUI, EditorUI) {
    void onSettings(CCObject* sender) {
        asEditorLevel(m_editorLayer ? m_editorLayer->m_level : nullptr, [&] { EditorUI::onSettings(sender); });
    }
};

class $modify(LevelEditEditorPause, EditorPauseLayer) {
    void customSetup() {
        asEditorLevel(m_editorLayer ? m_editorLayer->m_level : nullptr, [this] { EditorPauseLayer::customSetup(); });
    }
};

class $modify(LevelEditTools, LevelTools) {
    static bool verifyLevelIntegrity(gd::string str, int id) {
        if (s_hack) return true;
        return LevelTools::verifyLevelIntegrity(str, id);
    }
};
