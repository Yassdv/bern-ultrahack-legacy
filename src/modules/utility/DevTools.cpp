// Toggle DevTools: opens / closes Geode's DevTools mod (same as pressing F11).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

#ifdef GEODE_IS_WINDOWS
#include <Windows.h>
#endif

using namespace geode::prelude;
using namespace bern;

$execute {
    Registry::button("utility.devtools", "Toggle DevTools", cat::Utility, [] {
        if (!Loader::get()->isModLoaded("geode.devtools")) {
            Notification::create("Install the DevTools mod first", NotificationIcon::Error)->show();
            return;
        }
#ifdef GEODE_IS_WINDOWS
        INPUT inputs[2]{};
        inputs[0].type = inputs[1].type = INPUT_KEYBOARD;
        inputs[0].ki.wVk = inputs[1].ki.wVk = VK_F11;
        inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(2, inputs, sizeof(INPUT));
#endif
    }).desc("Opens Geode DevTools (needs the DevTools mod).");
}
