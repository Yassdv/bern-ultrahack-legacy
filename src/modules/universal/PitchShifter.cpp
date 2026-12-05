// Changes the pitch of the music (not its speed) with an FMOD pitch shift effect.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <fmod_dsp_effects.h>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.pitch-shifter");
static FMOD::DSP* s_dsp = nullptr;

static void apply() {
    auto engine = FMODAudioEngine::sharedEngine();
    if (!engine || !engine->m_system || !engine->m_backgroundMusicChannel) return;
    auto channel = engine->m_backgroundMusicChannel;

    if (!s_hack) {
        if (s_dsp) {
            channel->removeDSP(s_dsp);
            s_dsp->release();
            s_dsp = nullptr;
        }
        return;
    }
    if (!s_dsp) {
        if (engine->m_system->createDSPByType(FMOD_DSP_TYPE_PITCHSHIFT, &s_dsp) != FMOD_OK) {
            s_dsp = nullptr;
            return;
        }
        channel->addDSP(0, s_dsp);
    }
    s_dsp->setParameterFloat(FMOD_DSP_PITCHSHIFT_PITCH, s_hack->optNum("pitch"));
}

$execute {
    Registry::toggle("universal.pitch-shifter", "Pitch Shifter", cat::Universal)
        .desc("Raises or lowers the pitch of the music without changing its speed.")
        .floatOpt("pitch", "Pitch", 1.f, 0.5f, 2.f, "%.2fx")
        .onChange([](Hack&) { apply(); });
}

$on_mod(Loaded) {
    queueInMainThread(apply);
}
