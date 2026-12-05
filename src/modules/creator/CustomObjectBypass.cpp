// Custom Object Bypass: saves custom objects of any size (no object count limit).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("creator.custom-object-bypass");

$execute {
    Registry::toggle("creator.custom-object-bypass", "Custom Object Bypass", cat::Creator)
        .desc("Removes the object limit when saving a custom object.");
}

class $modify(CustomObjectEditorUI, EditorUI) {
    void onNewCustomItem(CCObject* sender) {
        if (!s_hack) return EditorUI::onNewCustomItem(sender);
        CCArray* objects = m_selectedObjects;
        if (!objects || objects->count() == 0) {
            if (!m_selectedObject) return EditorUI::onNewCustomItem(sender);
            objects = CCArray::create();
            objects->addObject(m_selectedObject);
        }
        GameManager::get()->addNewCustomObject(copyObjects(objects, false, false));
        m_selectedObjectIndex = 0;
        reloadCustomItems();
    }
};
