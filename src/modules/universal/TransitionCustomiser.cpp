// Speed and colour of the fade between scenes. Also applies No Transition.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/CCTransitionFade.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_none("universal.no-transition");
static HackRef s_custom("universal.transition-customiser");

$execute {
    Registry::toggle("universal.transition-customiser", "Transition Customiser", cat::Universal)
        .desc("Change how long the fade between menus lasts and its colour.")
        .floatOpt("duration", "Duration multiplier", 1.f, 0.f, 3.f, "%.2fx")
        .colorOpt("color", "Colour", 0x000000);
}

class $modify(CustomTransitionFade, CCTransitionFade) {
    // same as cocos: black fade, but through our hook below
    static CCTransitionFade* create(float duration, CCScene* scene) {
        return CCTransitionFade::create(duration, scene, ccc3(0, 0, 0));
    }

    static CCTransitionFade* create(float duration, CCScene* scene, ccColor3B const& color) {
        ccColor3B tint = color;
        if (s_none) {
            duration = 0.f;
        } else if (s_custom) {
            duration *= s_custom->optNum("duration");
            auto rgb = static_cast<uint32_t>(s_custom->optNum("color"));
            tint = { static_cast<GLubyte>(rgb >> 16), static_cast<GLubyte>(rgb >> 8), static_cast<GLubyte>(rgb) };
        }
        return CCTransitionFade::create(duration, scene, tint);
    }
};
