#include "Frame.hpp"

#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <vector>

#ifdef GEODE_IS_WINDOWS
#include <Windows.h>
#endif

using namespace geode::prelude;

namespace bern::frame {
    static std::vector<std::function<void(float)>>& list() {
        static std::vector<std::function<void(float)>> fns;
        return fns;
    }

    void add(std::function<void(float)> fn) {
        list().push_back(std::move(fn));
    }

    bool focused() {
#ifdef GEODE_IS_WINDOWS
        DWORD pid = 0;
        GetWindowThreadProcessId(GetForegroundWindow(), &pid);
        return pid == GetCurrentProcessId();
#else
        return true;
#endif
    }
}

class $modify(FrameScheduler, CCScheduler) {
    void update(float dt) {
        CCScheduler::update(dt);
        for (auto& fn : bern::frame::list()) fn(dt);
    }
};
