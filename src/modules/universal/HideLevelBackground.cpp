// Hide Level Background: no background image in levels (plain colour). Small FPS gain, cleaner view.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.hide-level-bg");

$execute {
    Registry::toggle("universal.hide-level-bg", "Hide Level Background", cat::Universal)
        .desc("Hides the background image of levels.");
}

class $modify(HideBgLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        static bool hidden = false;
        if (!m_background) return;
        if (s_hack) {
            m_background->setVisible(false);
            hidden = true;
        } else if (hidden) {
            m_background->setVisible(true);
            hidden = false;
        }
    }
};
