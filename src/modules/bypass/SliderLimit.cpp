// Slider Limit: sliders (menus, editor, triggers) can be dragged past their ends.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/SliderTouchLogic.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("bypass.slider-limit");

$execute {
    Registry::toggle("bypass.slider-limit", "Slider Limit", cat::Bypass)
        .desc("Sliders can go below their minimum and above their maximum.");
}

class $modify(SliderLimitLogic, SliderTouchLogic) {
    void ccTouchMoved(CCTouch* touch, CCEvent* event) {
        if (!s_hack || !m_thumb) return SliderTouchLogic::ccTouchMoved(touch, event);
        // same as the game, without clamping the thumb to the bar
        auto offset = convertTouchToNodeSpace(touch) - m_position;
        if (m_rotated) m_thumb->setPosition({ 0.f, offset.y });
        else m_thumb->setPosition({ offset.x, 0.f });
        if (m_activateThumb) m_thumb->activate();
        if (m_slider) m_slider->updateBar();
    }
};
