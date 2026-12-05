#include "Keybinds.hpp"
#include "Registry.hpp"
#include "I18n.hpp"

#include <Geode/Geode.hpp>
#include <imgui.h>
#include <algorithm>
#include <unordered_map>

using namespace geode::prelude;

namespace bern::keybinds {
    static std::unordered_map<std::string, Keybind> s_binds;
    static std::string s_capture;
    static std::function<void()> s_menuCallback;

    static void save() {
        auto obj = matjson::Value::object();
        for (auto& [id, bind] : s_binds) obj[id] = bind.toString();
        Mod::get()->setSavedValue("keybinds", obj);
    }

    static void load() {
        s_binds.clear();
        auto obj = Mod::get()->getSavedValue<matjson::Value>("keybinds", matjson::Value::object());
        if (obj.isObject()) {
            for (auto& entry : obj) {
                auto key = entry.getKey();
                auto str = entry.asString();
                if (!key || !str.isOk()) continue;
                auto bind = Keybind::fromString(str.unwrap());
                if (bind.isOk()) s_binds[*key] = bind.unwrap();
            }
        }
        if (!s_binds.contains(MenuId)) s_binds[MenuId] = Keybind(KEY_Tab, KeyboardModifier::None);

        // default keys, given once (they can be changed or removed afterwards)
        constexpr std::pair<const char*, enumKeyCodes> Defaults[] = {
            { "level.startpos-prev", KEY_Q },
            { "level.startpos-next", KEY_E },
        };
        if (!Mod::get()->getSavedValue<bool>("keybind-defaults-1", false)) {
            for (auto [id, key] : Defaults) {
                if (!s_binds.contains(id)) s_binds[id] = Keybind(key, KeyboardModifier::None);
            }
            Mod::get()->setSavedValue("keybind-defaults-1", true);
            save();
        }
    }

    static bool isModifierKey(enumKeyCodes key) {
        switch (key) {
            case KEY_Shift: case KEY_LeftShift: case KEY_RightShift:
            case KEY_Control: case KEY_LeftControl: case KEY_RightContol:
            case KEY_Alt: case KEY_LeftMenu: case KEY_RightMenu:
            case KEY_LeftWindowsKey: case KEY_RightWindowsKey:
                return true;
            default: return false;
        }
    }

    // Don't fire binds while the player is typing somewhere.
    static bool isTyping() {
        if (ImGui::GetCurrentContext() && ImGui::GetIO().WantTextInput) return true;
        return CCIMEDispatcher::sharedDispatcher()->hasDelegate();
    }

    static bool onKey(KeyboardInputData& data) {
        if (data.action != KeyboardInputData::Action::Press) return false;

        if (!s_capture.empty()) {
            if (data.key == KEY_Escape) {
                s_capture.clear();
                return true;
            }
            if (isModifierKey(data.key)) return true; // wait for the real key
            set(s_capture, Keybind(data.key, data.modifiers));
            s_capture.clear();
            return true;
        }

        Keybind pressed(data.key, data.modifiers);

        // the menu key also works while typing in the menu's search box
        if (auto menu = get(MenuId); menu && *menu == pressed && !CCIMEDispatcher::sharedDispatcher()->hasDelegate()) {
            if (s_menuCallback) s_menuCallback();
            return true;
        }

        if (isTyping()) return false;

        bool inEditor = LevelEditorLayer::get() != nullptr;
        bool blockInEditor = Registry::on("keybinds.disable-editor");

        for (auto& [id, bind] : s_binds) {
            if (!(bind == pressed)) continue;
            if (id == MenuId) continue;
            if (inEditor && blockInEditor) continue;
            if (auto hack = Registry::find(id)) Registry::trigger(*hack);
        }
        return false;
    }

    void init() {
        load();
        // run before ImGui's own listener so the menu key is never swallowed by a text box
        KeyboardInputEvent().listen([](KeyboardInputData& data) -> bool {
            return onKey(data);
        }, -100).leak();
    }

    std::optional<Keybind> get(std::string const& id) {
        auto it = s_binds.find(id);
        if (it == s_binds.end()) return std::nullopt;
        return it->second;
    }

    void set(std::string const& id, Keybind bind) {
        s_binds[id] = bind;
        save();
    }

    void clear(std::string const& id) {
        if (id == MenuId) return; // the menu must stay reachable
        s_binds.erase(id);
        save();
    }

    void clearAll() {
        auto menu = get(MenuId);
        s_binds.clear();
        if (menu) s_binds[MenuId] = *menu;
        save();
    }

    std::vector<std::pair<std::string, Keybind>> list() {
        std::vector<std::pair<std::string, Keybind>> out(s_binds.begin(), s_binds.end());
        std::sort(out.begin(), out.end(), [](auto const& a, auto const& b) { return a.first < b.first; });
        return out;
    }

    void beginCapture(std::string id) { s_capture = std::move(id); }
    void cancelCapture() { s_capture.clear(); }
    bool capturing() { return !s_capture.empty(); }
    std::string const& captureTarget() { return s_capture; }

    void setMenuCallback(std::function<void()> cb) { s_menuCallback = std::move(cb); }

    std::string label(std::string const& id) {
        auto bind = get(id);
        if (!bind || bind->key == KEY_None) return tr("ui.keybind.none");
        return bind->toString();
    }
}
