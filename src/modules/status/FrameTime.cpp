// Frame time in milliseconds, with the worst frame of the last second (spots stutters).
#include "Status.hpp"

#include <Geode/Geode.hpp>
#include <algorithm>
#include <chrono>

using namespace geode::prelude;
using namespace bern;

using Clock = std::chrono::steady_clock;

$execute {
    status::addItem("status.frame-time", "Frame Time", 2, status::TopLeft, "{}", [](PlayLayer*) {
        static auto last = Clock::now();
        static auto windowStart = last;
        static double worst = 0, shownWorst = 0, shownAvg = 0, total = 0;
        static int frames = 0;
        auto now = Clock::now();
        double ms = std::chrono::duration<double, std::milli>(now - last).count();
        last = now;
        worst = std::max(worst, ms);
        total += ms;
        ++frames;
        if (now - windowStart >= std::chrono::seconds(1)) {
            shownAvg = total / frames;
            shownWorst = worst;
            worst = total = 0;
            frames = 0;
            windowStart = now;
        }
        return fmt::format("{:.2f} ms (max {:.1f})", shownAvg, shownWorst);
    }).desc("Average time per frame over the last second, and the slowest frame (stutters).");
}
