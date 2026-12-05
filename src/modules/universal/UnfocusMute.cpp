// Mute When Unfocused: silences the game while you're in another window.
#include <core/Registry.hpp>
#include <utils/Frame.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.unfocus-mute");
static bool s_muted = false;

static void setMuted(bool muted) {
    if (muted == s_muted) return;
    auto engine = FMODAudioEngine::sharedEngine();
    FMOD::ChannelGroup* master = nullptr;
    if (!engine || !engine->m_system || engine->m_system->getMasterChannelGroup(&master) != FMOD_OK || !master) return;
    master->setMute(muted);
    s_muted = muted;
}

$execute {
    Registry::toggle("universal.unfocus-mute", "Mute When Unfocused", cat::Universal)
        .desc("Mutes music and sounds while the game window is not focused.")
        .onChange([](Hack& h) { if (!h.isActive()) setMuted(false); });
}

$on_mod(Loaded) {
    static float s_timer = 0.f;
    frame::add([](float dt) {
        s_timer += dt;
        if (s_timer < 0.1f) return;
        s_timer = 0.f;
        setMuted(s_hack && !frame::focused());
    });
}
