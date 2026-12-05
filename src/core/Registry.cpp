#include "Registry.hpp"
#include "Rules.hpp"
#include "SafeMode.hpp"

#include <Geode/Geode.hpp>
#include <algorithm>
#include <cmath>
#include <unordered_map>

using namespace geode::prelude;

namespace bern {
    std::vector<std::string_view> const& cat::order() {
        static std::vector<std::string_view> order = {
            Menu, Favourites, Bypass, Creator, Cosmetic, Level, Status, Universal, Safety, Utility,
            Display, Interface, Speedhack, Keybinds, Replay, Screenshot, Profiles,
        };
        return order;
    }

    // ---- Hack ----

    bool Hack::isActive() const {
        return isOn() && safe::allowed(*this);
    }

    // ---- Registry ----

    std::deque<Hack>& Registry::all() {
        static std::deque<Hack> hacks;
        return hacks;
    }

    static std::unordered_map<std::string, Hack*>& index() {
        static std::unordered_map<std::string, Hack*> map;
        return map;
    }

    static Hack& make(std::string id, std::string name, std::string category, HackType type) {
        if (auto old = Registry::find(id)) {
            log::warn("Hack '{}' registered twice", id);
            return *old;
        }
        auto& h = Registry::all().emplace_back();
        h.id = std::move(id);
        h.name = std::move(name);
        h.category = std::move(category);
        h.type = type;
        index()[h.id] = &h;
        return h;
    }

    HackBuilder Registry::toggle(std::string id, std::string name, std::string category) {
        return HackBuilder(make(std::move(id), std::move(name), std::move(category), HackType::Toggle));
    }

    HackBuilder Registry::value(std::string id, std::string name, std::string category, float def, float min, float max, const char* fmt) {
        auto& h = make(std::move(id), std::move(name), std::move(category), HackType::Value);
        h.defValue = h.value = def;
        h.min = min;
        h.max = max;
        h.format = fmt;
        return HackBuilder(h);
    }

    HackBuilder Registry::button(std::string id, std::string name, std::string category, std::function<void()> action) {
        auto& h = make(std::move(id), std::move(name), std::move(category), HackType::Button);
        h.action = std::move(action);
        return HackBuilder(h);
    }

    HackBuilder Registry::custom(std::string id, std::string name, std::string category, std::function<void()> draw) {
        auto& h = make(std::move(id), std::move(name), std::move(category), HackType::Custom);
        h.draw = std::move(draw);
        return HackBuilder(h);
    }

    Hack* Registry::find(std::string_view id) {
        auto& map = index();
        auto it = map.find(std::string(id));
        return it == map.end() ? nullptr : it->second;
    }

    bool Registry::on(std::string_view id) {
        auto h = find(id);
        return h && h->isActive();
    }

    static void changed(Hack& hack) {
        if (hack.onChange) hack.onChange(hack);
        safe::onCheatChanged(hack);
        Registry::save();
    }

    void Registry::setEnabled(Hack& hack, bool enabled) {
        if (hack.enabled == enabled) return;
        hack.enabled = enabled;
        changed(hack);
    }

    void Registry::setValue(Hack& hack, float value) {
        if (hack.value == value) return;
        hack.value = value;
        changed(hack);
    }

    void Registry::optionChanged(Hack& hack) {
        changed(hack);
    }

    void Registry::trigger(Hack& hack) {
        switch (hack.type) {
            case HackType::Toggle: setEnabled(hack, !hack.enabled); break;
            case HackType::Button: if (hack.action) hack.action(); break;
            case HackType::Value: setValue(hack, hack.value != hack.defValue ? hack.defValue : hack.max); break;
            default: break;
        }
    }

    // ---- Persistence ----

    matjson::Value Registry::snapshot() {
        auto root = matjson::Value::object();
        for (auto& h : all()) {
            auto obj = matjson::Value::object();
            if (h.type == HackType::Toggle) obj["on"] = h.enabled;
            if (h.type == HackType::Value) obj["value"] = h.value;
            if (!h.options.empty()) {
                auto opts = matjson::Value::object();
                for (auto& o : h.options) {
                    switch (o.type) {
                        case OptionType::Toggle: opts[o.key] = o.vBool; break;
                        case OptionType::Text: opts[o.key] = o.vText; break;
                        default: opts[o.key] = o.vNum; break;
                    }
                }
                obj["opts"] = opts;
            }
            if (obj.size() > 0) root[h.id] = obj;
        }
        return root;
    }

    void Registry::apply(matjson::Value const& state) {
        if (!state.isObject()) return;
        for (auto& h : all()) {
            if (!state.contains(h.id)) continue;
            auto const& obj = state[h.id];
            if (h.type == HackType::Toggle) h.enabled = obj["on"].asBool().unwrapOr(h.defEnabled);
            if (h.type == HackType::Value) h.value = static_cast<float>(obj["value"].asDouble().unwrapOr(h.defValue));
            auto const& opts = obj["opts"];
            for (auto& o : h.options) {
                if (!opts.contains(o.key)) continue;
                switch (o.type) {
                    case OptionType::Toggle: o.vBool = opts[o.key].asBool().unwrapOr(o.defBool); break;
                    case OptionType::Text: o.vText = opts[o.key].asString().unwrapOr(o.defText); break;
                    default: o.vNum = rules::sanitize(o, static_cast<float>(opts[o.key].asDouble().unwrapOr(o.defNum))); break;
                }
            }
            if (h.type == HackType::Value && h.min < h.max && std::isfinite(h.value)) h.value = std::clamp(h.value, h.min, h.max);
            if (h.type == HackType::Value && !std::isfinite(h.value)) h.value = h.defValue;
        }
        for (auto& h : all()) {
            if (h.onChange) h.onChange(h);
        }
    }

    static bool s_loaded = false;
    static bool s_dirty = false;

    void Registry::load() {
        Registry::apply(Mod::get()->getSavedValue<matjson::Value>("hacks", matjson::Value::object()));
        s_loaded = true;
    }

    void Registry::save() {
        // avoid overwriting the save with defaults before it was read
        if (!s_loaded || s_dirty) return;
        // batch every change made this frame into one snapshot
        s_dirty = true;
        queueInMainThread([] {
            s_dirty = false;
            Mod::get()->setSavedValue("hacks", snapshot());
        });
    }

    void Registry::resetAll() {
        for (auto& h : all()) {
            h.enabled = h.defEnabled;
            h.value = h.defValue;
            for (auto& o : h.options) {
                o.vBool = o.defBool;
                o.vNum = o.defNum;
                o.vText = o.defText;
            }
            if (h.onChange) h.onChange(h);
        }
        save();
    }
}
