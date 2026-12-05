#pragma once

// Safe Mode rules as plain functions: no game, no Geode, so they can be unit tested.
#include "Hack.hpp"
#include <matjson.hpp>
#include <optional>
#include <string>
#include <vector>

namespace bern::rules {
    // A ruleset limits which hacks may be used (e.g. "Legit" forbids every cheat).
    struct Ruleset {
        std::string name;
        bool noCheats = false;          // forbid every isCheat hack
        std::vector<std::string> deny;  // forbidden hack ids
        std::vector<std::string> allow; // if not empty: only these hacks (+ non-cheats) are allowed
        bool builtin = true;
    };

    // The switches of the Safety window that decide whether cheats may run at all.
    struct Switches {
        bool disableCheats = false;
        bool autoSafe = true; // without Auto Safe Mode the save can't be protected, so no cheats
    };

    std::vector<Ruleset> builtins();
    // A ruleset from a user JSON file; nullopt when it isn't an object.
    std::optional<Ruleset> parse(matjson::Value const& json, std::string const& fallbackName);

    bool cheatsPermitted(Ruleset const& rules, Switches switches);
    // Hack may be used under these rules.
    bool allowed(Ruleset const& rules, Hack const& hack, bool cheatsPermitted);
    // Hack counts as cheating: on (or a cheat option off its default) and allowed to run.
    bool isCheating(Ruleset const& rules, Hack const& hack, bool cheatsPermitted);

    // A saved or imported option value brought back in range (a combo index out of range crashes the menu).
    float sanitize(Option const& option, float value);
}
