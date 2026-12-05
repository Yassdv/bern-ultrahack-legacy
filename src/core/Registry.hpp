#pragma once

#include "Hack.hpp"
#include <deque>
#include <matjson.hpp>
#include <string_view>

namespace bern {
    // Category ids, in default window order.
    namespace cat {
        inline constexpr const char* Menu = "menu";
        inline constexpr const char* Favourites = "favourites"; // hacks you starred (no hack registers here)
        inline constexpr const char* Bypass = "bypass";
        inline constexpr const char* Creator = "creator";
        inline constexpr const char* Cosmetic = "cosmetic";
        inline constexpr const char* Level = "level";
        inline constexpr const char* Status = "status";
        inline constexpr const char* Universal = "universal";
        inline constexpr const char* Safety = "safety";
        inline constexpr const char* Utility = "utility";
        inline constexpr const char* Display = "display";
        inline constexpr const char* Interface = "interface";
        inline constexpr const char* Speedhack = "speedhack";
        inline constexpr const char* Keybinds = "keybinds";
        inline constexpr const char* Replay = "replay";
        inline constexpr const char* Screenshot = "screenshot";
        inline constexpr const char* Profiles = "profiles";

        std::vector<std::string_view> const& order();
    }

    class Registry {
    public:
        static HackBuilder toggle(std::string id, std::string name, std::string category);
        static HackBuilder value(std::string id, std::string name, std::string category,
                                 float def, float min, float max, const char* fmt = "%.2f");
        static HackBuilder button(std::string id, std::string name, std::string category, std::function<void()> action);
        static HackBuilder custom(std::string id, std::string name, std::string category, std::function<void()> draw);

        static std::deque<Hack>& all();
        static Hack* find(std::string_view id);
        // Shortcut for hooks: is this hack active right now?
        static bool on(std::string_view id);

        static void setEnabled(Hack& hack, bool enabled);
        static void setValue(Hack& hack, float value);
        static void optionChanged(Hack& hack);
        static void trigger(Hack& hack); // keybind / click behaviour

        // Persistence (Mod saved values)
        static void load();
        static void save();
        static void resetAll();
        // Snapshot of every hack value, used by profiles later.
        static matjson::Value snapshot();
        static void apply(matjson::Value const& state);
    };

    // Cached lookup for hot hooks: `static HackRef noGlow("no-glow"); if (noGlow) ...`
    class HackRef {
        std::string_view m_id;
        Hack* m_hack = nullptr;
    public:
        constexpr explicit HackRef(std::string_view id) : m_id(id) {}
        Hack* get() {
            if (!m_hack) m_hack = Registry::find(m_id);
            return m_hack;
        }
        Hack* operator->() { return get(); }
        explicit operator bool() {
            auto h = get();
            return h && h->isActive();
        }
    };
}
