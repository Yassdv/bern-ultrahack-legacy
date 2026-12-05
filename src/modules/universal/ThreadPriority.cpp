// Asks Windows to give the game more CPU time than background programs.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

#ifdef GEODE_IS_WINDOWS
#include <Windows.h>
#endif

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.thread-priority");

// must run on the main (game) thread
static void apply() {
#ifdef GEODE_IS_WINDOWS
    bool on = static_cast<bool>(s_hack);
    SetPriorityClass(GetCurrentProcess(), on ? HIGH_PRIORITY_CLASS : NORMAL_PRIORITY_CLASS);
    SetThreadPriority(GetCurrentThread(), on ? THREAD_PRIORITY_HIGHEST : THREAD_PRIORITY_NORMAL);
#endif
}

$execute {
    Registry::toggle("universal.thread-priority", "Thread Priority", cat::Universal)
        .desc("Gives the game high CPU priority. Can help with stutters when other programs are running.")
        .onChange([](Hack&) { apply(); });
}

$on_mod(Loaded) {
    queueInMainThread(apply);
}
