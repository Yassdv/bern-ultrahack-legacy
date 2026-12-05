#include "Rules.hpp"

#include <algorithm>
#include <cmath>

namespace bern::rules {
    std::vector<Ruleset> builtins() {
        return {
            { .name = "Standard" },
            { .name = "Legit", .noCheats = true },
            // strict legit: no cheats, and the visual hacks that help you play are off too
            { .name = "Strict Legit", .noCheats = true, .deny = {
                "cosmetic.hide-pause-menu", "cosmetic.hide-player", "cosmetic.no-camera", "cosmetic.no-camera-zoom",
                "cosmetic.no-dash-fire", "cosmetic.no-ghost-trail", "cosmetic.no-mirror", "cosmetic.no-shaders",
                "cosmetic.no-wave-trail", "cosmetic.player-on-top",
                "level.pause-buffering", "replay.autoclicker", "level.auto-coins", "level.force-ice",
                "level.force-platformer", "level.frame-stepper", "level.frame-step", "level.hitbox-multiplier",
                "level.instant-complete", "level.jump-hack", "level.noclip", "level.no-collision", "level.random-seed",
                "level.show-hitboxes", "level.show-layout",
            } },
        };
    }

    std::optional<Ruleset> parse(matjson::Value const& json, std::string const& fallbackName) {
        if (!json.isObject()) return std::nullopt;
        Ruleset r;
        r.builtin = false;
        r.name = json["name"].asString().unwrapOr(fallbackName);
        r.noCheats = json["noCheats"].asBool().unwrapOr(false);
        auto readList = [](matjson::Value const& list, std::vector<std::string>& out) {
            if (!list.isArray()) return;
            for (auto const& id : list) {
                if (id.isString()) out.push_back(id.asString().unwrap());
            }
        };
        readList(json["deny"], r.deny);
        readList(json["allow"], r.allow);
        return r;
    }

    static bool contains(std::vector<std::string> const& list, std::string const& id) {
        return std::find(list.begin(), list.end(), id) != list.end();
    }

    bool cheatsPermitted(Ruleset const& rules, Switches switches) {
        return !switches.disableCheats && switches.autoSafe && !rules.noCheats;
    }

    bool allowed(Ruleset const& rules, Hack const& hack, bool cheatsPermitted) {
        if (contains(rules.deny, hack.id)) return false;
        if (hack.isCheat) {
            if (!cheatsPermitted) return false;
            if (!rules.allow.empty() && !contains(rules.allow, hack.id)) return false;
        }
        return true;
    }

    bool isCheating(Ruleset const& rules, Hack const& hack, bool cheatsPermitted) {
        if (!hack.isOn() || !allowed(rules, hack, cheatsPermitted)) return false;
        if (hack.isCheat) return true;
        if (!cheatsPermitted) return false;
        return std::any_of(
            hack.options.begin(), hack.options.end(), [](Option const& o) { return o.isCheat && !o.isDefault(); });
    }

    float sanitize(Option const& o, float v) {
        if (!std::isfinite(v)) return o.defNum;
        switch (o.type) {
            case OptionType::Combo:
                return o.choices.empty() ? 0.f
                                         : std::clamp(std::round(v), 0.f, static_cast<float>(o.choices.size() - 1));
            case OptionType::Color: return std::clamp(std::round(v), 0.f, static_cast<float>(0xFFFFFF));
            case OptionType::Int: return o.min < o.max ? std::clamp(std::round(v), o.min, o.max) : std::round(v);
            default: return o.min < o.max ? std::clamp(v, o.min, o.max) : v;
        }
    }
}
