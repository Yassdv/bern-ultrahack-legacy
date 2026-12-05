// Hide Attempts: hides the "Attempt N" text.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.hide-attempts");

$execute {
    Registry::toggle("cosmetic.hide-attempts", "Hide Attempts", cat::Cosmetic)
        .desc("Hides the \"Attempt N\" text at the start of the level.");
}

class $modify(HideAttemptsLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        // only puts back what we hid, so GD's own settings still decide otherwise
        static bool hidden = false;
        CCNode* nodes[] = { m_attemptLabel };
        if (s_hack) {
            for (auto node : nodes) if (node) node->setVisible(false);
            hidden = true;
        } else if (hidden) {
            for (auto node : nodes) if (node) node->setVisible(true);
            hidden = false;
        }
    }
};
