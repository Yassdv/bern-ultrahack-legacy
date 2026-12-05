// Auto Deafen: presses your Discord deafen shortcut when you reach a percentage,
// and presses it again when you die, restart or leave.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#ifdef GEODE_IS_WINDOWS
#include <Windows.h>
#endif

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.auto-deafen");
static bool s_deafened = false;

// cocos key codes are Windows virtual-key codes on Windows
static void pressShortcut() {
#ifdef GEODE_IS_WINDOWS
    auto bind = Keybind::fromString(s_hack->optText("keys"));
    if (!bind.isOk()) return;
    auto [key, mods] = bind.unwrap();
    std::vector<WORD> keys;
    if (mods & KeyboardModifier::Control) keys.push_back(VK_CONTROL);
    if (mods & KeyboardModifier::Shift) keys.push_back(VK_SHIFT);
    if (mods & KeyboardModifier::Alt) keys.push_back(VK_MENU);
    keys.push_back(static_cast<WORD>(key));

    std::vector<INPUT> inputs;
    for (auto vk : keys) {
        INPUT in{};
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = vk;
        inputs.push_back(in);
    }
    for (auto it = keys.rbegin(); it != keys.rend(); ++it) {
        INPUT in{};
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = *it;
        in.ki.dwFlags = KEYEVENTF_KEYUP;
        inputs.push_back(in);
    }
    SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT));
#endif
}

static void undeafen() {
    if (!s_deafened) return;
    s_deafened = false;
    if (s_hack.get()) pressShortcut();
}

$execute {
    Registry::toggle("level.auto-deafen", "Auto Deafen", cat::Level)
        .desc("Presses your Discord deafen shortcut at a percentage, and again when the attempt ends. "
              "Set the same shortcut in Discord (Keybinds > Toggle Deafen).")
        .floatOpt("percent", "Percentage", 50.f, 0.f, 100.f, "%.0f%%")
        .textOpt("keys", "Shortcut", "Ctrl+Shift+D")
        .toggleOpt("practice", "Also in practice", false);
}

class $modify(AutoDeafenPlayLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (!s_hack || s_deafened || !m_player1 || m_player1->m_isDead) return;
        if (m_isPracticeMode && !s_hack->optBool("practice")) return;
        if (this->getCurrentPercent() < s_hack->optNum("percent")) return;
        s_deafened = true;
        pressShortcut();
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        PlayLayer::destroyPlayer(player, object);
        if (player && player->m_isDead) undeafen();
    }

    void resetLevel() {
        undeafen();
        PlayLayer::resetLevel();
    }

    void onQuit() {
        undeafen();
        PlayLayer::onQuit();
    }
};
