// Frames per second, averaged over a quarter of a second.
#include "Status.hpp"

#include <Geode/Geode.hpp>
#include <chrono>

using namespace geode::prelude;
using namespace bern;

using Clock = std::chrono::steady_clock;

$execute {
    status::addItem("status.fps", "FPS Counter", 0, status::TopLeft, "{} FPS", [](PlayLayer*) {
        static auto last = Clock::now();
        static int frames = 0;
        static double fps = 0;
        ++frames;
        auto now = Clock::now();
        double elapsed = std::chrono::duration<double>(now - last).count();
        if (elapsed >= 0.25) {
            fps = frames / elapsed;
            frames = 0;
            last = now;
        }
        return fmt::format("{:.0f}", fps);
    }).desc("Frames rendered per second.");
}
