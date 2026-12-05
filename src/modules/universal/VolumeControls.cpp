// Volume: music and sound effect sliders in the menu (same values as GD's settings).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <imgui.h>

using namespace geode::prelude;
using namespace bern;

static void slider(const char* label, float current, void (*set)(float)) {
    float percent = current * 100.f;
    if (ImGui::SliderFloat(label, &percent, 0.f, 100.f, "%.0f%%")) set(percent / 100.f);
}

static void draw() {
    auto engine = FMODAudioEngine::sharedEngine();
    if (!engine) return;
    slider("Music##volume", engine->m_musicVolume, [](float v) {
        FMODAudioEngine::sharedEngine()->setBackgroundMusicVolume(v);
        GameManager::get()->m_bgVolume = v;
    });
    slider("SFX##volume", engine->m_sfxVolume, [](float v) {
        FMODAudioEngine::sharedEngine()->setEffectsVolume(v);
        GameManager::get()->m_sfxVolume = v;
    });
}

$execute {
    Registry::custom("universal.volume", "Volume", cat::Universal, draw)
        .desc("Music and sound effect volume, without opening GD's settings.");
}
