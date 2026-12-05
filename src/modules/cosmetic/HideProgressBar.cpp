// Hide Progress Bar: hides the progress bar at the top.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.hide-progress-bar");

$execute {
    Registry::toggle("cosmetic.hide-progress-bar", "Hide Progress Bar", cat::Cosmetic)
        .desc("Hides the progress bar at the top of the screen.");
}

class $modify(HideProgressLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        // only puts back what we hid, so GD's own settings still decide otherwise
        static bool hidden = false;
        CCNode* nodes[] = { m_progressBar };
        if (s_hack) {
            for (auto node : nodes) if (node) node->setVisible(false);
            hidden = true;
        } else if (hidden) {
            for (auto node : nodes) if (node) node->setVisible(true);
            hidden = false;
        }
    }
};
