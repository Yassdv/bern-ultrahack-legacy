// Control the icon running in the main menu background yourself (click, Space, Up or W to jump).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/MenuGameLayer.hpp>
#include <imgui.h>

#ifdef GEODE_IS_WINDOWS
#include <Windows.h>
#endif

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.main-menu-play");
static bool s_mouseHeld = false;
static bool s_holding = false;

static bool jumpHeld() {
    if (ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureKeyboard) return false;
#ifdef GEODE_IS_WINDOWS
    if (!GetActiveWindow()) return false;
    auto down = [](int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; };
    if (s_mouseHeld && !down(VK_LBUTTON)) s_mouseHeld = false;
    return s_mouseHeld || down(VK_SPACE) || down(VK_UP) || down('W');
#else
    return s_mouseHeld;
#endif
}

$execute {
    Registry::toggle("universal.main-menu-play", "Main Menu Play", cat::Universal)
        .desc("Play as the main menu icon: click the background, Space, Up or W to jump.");
}

class $modify(PlayableMenuGameLayer, MenuGameLayer) {
    void tryJump(float dt) {
        if (!s_hack) MenuGameLayer::tryJump(dt); // the menu's own auto-jump
    }

    void resetPlayer() {
        MenuGameLayer::resetPlayer();
        s_holding = false;
    }

    void update(float dt) {
        MenuGameLayer::update(dt);
        auto player = m_playerObject;
        if (!s_hack || !player) return;
        // jumping as a spider in the menu crashes the game
        if (player->m_isSpider || player->m_isDead || m_isDestroyingPlayer) return;
        bool held = jumpHeld();
        if (held == s_holding) return;
        s_holding = held;
        if (held) player->pushButton(PlayerButton::Jump);
        else player->releaseButton(PlayerButton::Jump);
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent* event) {
        if (!s_hack) return MenuGameLayer::ccTouchBegan(touch, event);
        s_mouseHeld = true; // instead of blowing up the icon
        return true;
    }
};
