// Hide UI: hides the editor interface (bind it to a key to bring it back).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("creator.hide-ui");

static void apply() {
    if (auto ui = EditorUI::get()) ui->setVisible(!s_hack);
}

$execute {
    Registry::toggle("creator.hide-ui", "Hide UI", cat::Creator)
        .desc("Hides the editor interface. Give it a keybind to show it again.")
        .onChange([](Hack&) { apply(); });
}

class $modify(HideUIEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;
        if (s_hack) setVisible(false);
        return true;
    }
};
