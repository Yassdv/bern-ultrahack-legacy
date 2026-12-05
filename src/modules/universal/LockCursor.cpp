// Keeps the mouse inside the game window while playing a level.
#include <core/Registry.hpp>
#include <gui/Menu.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#ifdef GEODE_IS_WINDOWS
#include <Windows.h>
#endif

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.lock-cursor");
static bool s_locked = false;

static void unlock() {
    if (!s_locked) return;
    s_locked = false;
#ifdef GEODE_IS_WINDOWS
    ClipCursor(nullptr);
#endif
}

static void lock() {
#ifdef GEODE_IS_WINDOWS
    HWND hwnd = GetActiveWindow(); // null when the game is not focused
    if (!hwnd) return unlock();
    RECT rect;
    GetClientRect(hwnd, &rect);
    POINT tl{ rect.left, rect.top }, br{ rect.right, rect.bottom };
    ClientToScreen(hwnd, &tl);
    ClientToScreen(hwnd, &br);
    RECT screen{ tl.x, tl.y, br.x, br.y };
    ClipCursor(&screen);
    s_locked = true;
#endif
}

$execute {
    Registry::toggle("universal.lock-cursor", "Lock Cursor", cat::Universal)
        .desc("The mouse can't leave the window while you play (released when paused or when the menu is open).")
        .onChange([](Hack& h) { if (!h.isActive()) unlock(); });
}

class $modify(LockCursorPlayLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (s_hack && isPlaying(this) && !gui::isOpen()) lock();
        else unlock();
    }

    void levelComplete() {
        unlock();
        PlayLayer::levelComplete();
    }

    void pauseGame(bool unfocused) {
        unlock();
        PlayLayer::pauseGame(unfocused);
    }

    void onQuit() {
        unlock();
        PlayLayer::onQuit();
    }
};
