// The level music keeps playing during the end animation instead of fading out.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/FMODAudioEngine.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.no-music-fade");

$execute {
    Registry::toggle("universal.no-music-fade", "No Music Fade Out", cat::Universal)
        .desc("Music doesn't fade out when you complete a level.");
}

class $modify(NoFadeAudioEngine, FMODAudioEngine) {
    void fadeOutMusic(float duration, int channel) {
        if (s_hack) {
            if (auto pl = PlayLayer::get(); pl && pl->m_levelEndAnimationStarted) return;
        }
        FMODAudioEngine::fadeOutMusic(duration, channel);
    }
};
