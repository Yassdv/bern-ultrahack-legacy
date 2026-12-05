// Show Layout: hides decoration so only the gameplay objects remain. Applies when a level is opened.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.show-layout");

$execute {
    Registry::toggle("level.show-layout", "Show Layout", cat::Level)
        .desc("Hides decoration objects so you only see blocks, spikes, orbs and portals. Re-enter the level to apply.");
}

class $modify(LayoutPlayLayer, PlayLayer) {
    void addObject(GameObject* object) {
        if (s_hack && object && object->m_objectType == GameObjectType::Decoration && !object->m_isTrigger) {
            object->m_isHide = true;
        }
        PlayLayer::addObject(object);
    }
};
