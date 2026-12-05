#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace bern {
    // How a hack shows up in the menu.
    enum class HackType {
        Toggle, // on/off row
        Value,  // inline slider row (e.g. "Interface Scale 1x")
        Button, // runs an action
        Custom, // draws its own widget
    };

    // Extra settings shown in a hack's popup (the small triangle).
    enum class OptionType { Toggle, Float, Int, Combo, Text, Color };

    struct Option {
        std::string key; // saved under "<hack id>.<key>"
        std::string name;
        OptionType type = OptionType::Toggle;
        // default value: bool for Toggle, number for Float/Int/Combo/Color (0xRRGGBB), string for Text
        bool defBool = false;
        float defNum = 0.f;
        std::string defText;
        float min = 0.f, max = 1.f;
        const char* format = "%.2f";
        std::vector<std::string> choices;
        bool isCheat = false; // counts as a cheat when it differs from its default

        // live value
        bool vBool = false;
        float vNum = 0.f;
        std::string vText;

        bool isDefault() const;
    };

    struct Hack {
        std::string id;
        std::string name;
        std::string category;
        std::string desc;
        HackType type = HackType::Toggle;
        bool isCheat = false;

        // Toggle
        bool defEnabled = false;
        bool enabled = false;

        // Value
        float defValue = 0.f, value = 0.f, min = 0.f, max = 1.f;
        const char* format = "%.2f";

        std::function<void()> action;        // Button
        std::function<void(Hack&)> onChange; // after toggle/value change
        std::function<void()> draw;          // Custom (no draw = row that only opens its popup)
        std::function<void()> popupExtra;    // extra widgets at the bottom of the popup
        std::vector<Option> options;

        // True when the hack does something right now (respects rulesets / Disable Cheats).
        bool isActive() const;
        // True when the hack is switched on by the user, ignoring rulesets.
        bool isOn() const;

        Option* option(std::string_view key);
        bool optBool(std::string_view key);
        float optNum(std::string_view key);
        std::string const& optText(std::string_view key);
    };

    // Fluent builder used by modules: Registry::add(...).cheat().desc("...")
    class HackBuilder {
        Hack& m_hack;

    public:
        explicit HackBuilder(Hack& h) : m_hack(h) {}
        HackBuilder& cheat(bool v = true) {
            m_hack.isCheat = v;
            return *this;
        }
        HackBuilder& desc(std::string d) {
            m_hack.desc = std::move(d);
            return *this;
        }
        HackBuilder& def(bool v) {
            m_hack.defEnabled = m_hack.enabled = v;
            return *this;
        }
        HackBuilder& onChange(std::function<void(Hack&)> f) {
            m_hack.onChange = std::move(f);
            return *this;
        }
        HackBuilder& popupExtra(std::function<void()> f) {
            m_hack.popupExtra = std::move(f);
            return *this;
        }
        HackBuilder& toggleOpt(std::string key, std::string name, bool def = false, bool cheat = false);
        HackBuilder& floatOpt(std::string key, std::string name, float def, float min, float max,
            const char* fmt = "%.2f", bool cheat = false);
        HackBuilder& intOpt(std::string key, std::string name, int def, int min, int max, bool cheat = false);
        HackBuilder& comboOpt(std::string key, std::string name, std::vector<std::string> choices, int def = 0);
        HackBuilder& textOpt(std::string key, std::string name, std::string def = "");
        HackBuilder& colorOpt(std::string key, std::string name, uint32_t defRGB);
        Hack& get() { return m_hack; }
    };
}
