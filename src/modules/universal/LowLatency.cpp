// Low Latency Mode: the CPU waits for each frame to be shown before starting the next one,
// so the driver can't queue frames ahead (less input lag, slightly lower max FPS).
// Also asks Windows for a 1 ms timer so the FPS limiter wakes up on time.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/CCEGLView.hpp>

#ifdef GEODE_IS_WINDOWS
#include <Windows.h>
#include <timeapi.h>
#endif

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.low-latency");
static bool s_timer = false;

static void applyTimer() {
#ifdef GEODE_IS_WINDOWS
    bool on = s_hack && s_hack->optBool("timer");
    if (on == s_timer) return;
    s_timer = on;
    if (on) timeBeginPeriod(1);
    else timeEndPeriod(1);
#endif
}

$execute {
    Registry::toggle("universal.low-latency", "Low Latency Mode", cat::Universal)
        .desc("Reduces input lag by not letting the graphics driver queue frames. Costs a little FPS.")
        .toggleOpt("timer", "1 ms timer", true)
        .onChange([](Hack&) { applyTimer(); });
}

$on_mod(Loaded) {
    queueInMainThread(applyTimer);
}

class $modify(LowLatencyEGLView, CCEGLView) {
    void swapBuffers() {
        CCEGLView::swapBuffers();
        if (s_hack) glFinish();
    }
};
