// Hide Percentage: hides the percentage label.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.hide-percentage");

$execute {
    Registry::toggle("cosmetic.hide-percentage", "Hide Percentage", cat::Cosmetic)
        .desc("Hides the percentage next to the progress bar.");
}

class $modify(HidePercentLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        // only puts back what we hid, so GD's own settings still decide otherwise
        static bool hidden = false;
        CCNode* nodes[] = { m_percentageLabel };
        if (s_hack) {
            for (auto node : nodes) if (node) node->setVisible(false);
            hidden = true;
        } else if (hidden) {
            for (auto node : nodes) if (node) node->setVisible(true);
            hidden = false;
        }
    }
};
