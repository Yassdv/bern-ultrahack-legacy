// Trigger Value Bypass: trigger settings accept values outside their normal range.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/SetupTriggerPopup.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("creator.trigger-value-bypass");

$execute {
    Registry::toggle("creator.trigger-value-bypass", "Trigger Value Bypass", cat::Creator)
        .desc("Trigger values typed in are no longer clamped to their normal range.");
}

class $modify(TriggerBypassPopup, SetupTriggerPopup) {
    void unlimit() {
        for (auto& [property, limit] : m_shouldLimitValues) limit = false;
    }

    void valueChanged(int property, float value) {
        if (s_hack) unlimit();
        SetupTriggerPopup::valueChanged(property, value);
    }

    void updateValue(int property, float value) {
        if (s_hack) unlimit();
        SetupTriggerPopup::updateValue(property, value);
    }
};
