// Local time of day.
#include "Status.hpp"

#include <Geode/Geode.hpp>
#include <ctime>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("status.clock");

$execute {
    status::addItem("status.clock", "Clock", 80, status::TopRight, "{}", [](PlayLayer*) {
        auto now = std::time(nullptr);
        std::tm local{};
#ifdef GEODE_IS_WINDOWS
        localtime_s(&local, &now);
#else
        localtime_r(&now, &local);
#endif
        char buf[16];
        std::strftime(buf, sizeof(buf), s_hack->optBool("12h") ? "%I:%M %p" : "%H:%M", &local);
        return std::string(buf);
    })
        .desc("Current time.")
        .toggleOpt("12h", "12-hour clock", false);
}
