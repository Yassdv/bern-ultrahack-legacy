// Lets the music / sfx sliders go below the point where GD snaps them to 0%.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/OptionsLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.allow-low-volume");
constexpr float LowLimit = 0.05f;

// GD treats very low values as "off"; we let it see LowLimit (so the music keeps
// playing), then put back the exact value the slider is on.
template <class F>
static void withExactVolume(CCObject* sender, bool music, F&& original) {
    auto thumb = typeinfo_cast<SliderThumb*>(sender);
    float value = thumb ? thumb->getValue() : 1.f;
    bool low = s_hack && thumb && value > 0.f && value < LowLimit;
    if (low) thumb->setValue(LowLimit);
    original();
    if (!low) return;
    thumb->setValue(value);
    auto engine = FMODAudioEngine::sharedEngine();
    auto gm = GameManager::get();
    if (music) {
        gm->m_bgVolume = value;
        engine->setBackgroundMusicVolume(value);
    } else {
        gm->m_sfxVolume = value;
        engine->setEffectsVolume(value);
    }
}

$execute {
    Registry::toggle("universal.allow-low-volume", "Allow Low Volume", cat::Universal)
        .desc("Volume sliders can be set between 0% and 5% instead of snapping to 0.");
}

class $modify(LowVolumeOptionsLayer, OptionsLayer) {
    void musicSliderChanged(CCObject* sender) {
        withExactVolume(sender, true, [&] { OptionsLayer::musicSliderChanged(sender); });
    }
    // PauseLayer::sfxSliderChanged is the same function, so this covers both menus.
    void sfxSliderChanged(CCObject* sender) {
        withExactVolume(sender, false, [&] { OptionsLayer::sfxSliderChanged(sender); });
    }
};

class $modify(LowVolumePauseLayer, PauseLayer) {
    void musicSliderChanged(CCObject* sender) {
        withExactVolume(sender, true, [&] { PauseLayer::musicSliderChanged(sender); });
    }
};
