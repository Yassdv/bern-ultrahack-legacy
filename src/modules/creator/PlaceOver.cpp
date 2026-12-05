// Place Over: you can place an object on top of the same object (the editor normally refuses).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("creator.place-over");
static bool s_creating = false;

$execute {
    Registry::toggle("creator.place-over", "Place Over", cat::Creator)
        .desc("Lets you place objects on top of identical objects.");
}

class $modify(PlaceOverEditorUI, EditorUI) {
    void onCreateObject(int id) {
        s_creating = true;
        EditorUI::onCreateObject(id);
        s_creating = false;
    }
};

class $modify(PlaceOverLayer, LevelEditorLayer) {
    // "is there already something here?" answers no while placing
    GameObject* objectAtPosition(CCPoint position) {
        if (s_hack && s_creating) return nullptr;
        return LevelEditorLayer::objectAtPosition(position);
    }
};
