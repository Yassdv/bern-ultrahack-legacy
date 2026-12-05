// Hide Practice Buttons: hides the checkpoint buttons in practice mode.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.hide-practice-buttons");

$execute {
    Registry::toggle("cosmetic.hide-practice-buttons", "Hide Practice Buttons", cat::Cosmetic)
        .desc("Hides the checkpoint buttons in practice mode (the keys still work).");
}

class $modify(HidePracticeButtonsLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        // only puts back what we hid, so GD's own settings still decide otherwise
        static bool hidden = false;
        CCNode* nodes[] = { m_uiLayer ? m_uiLayer->m_checkpointMenu : nullptr };
        if (s_hack) {
            for (auto node : nodes) if (node) node->setVisible(false);
            hidden = true;
        } else if (hidden) {
            for (auto node : nodes) if (node) node->setVisible(true);
            hidden = false;
        }
    }
};
