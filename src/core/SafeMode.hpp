#pragma once

#include "Hack.hpp"
#include "Rules.hpp"
#include <string>
#include <vector>

namespace bern::safe {
    using Ruleset = rules::Ruleset;

    std::vector<Ruleset> const& rulesets();
    int currentRuleset();
    void setRuleset(int index);
    void reloadRulesets(); // re-read <config>/rulesets/*.json

    // Hack may be used under the current ruleset and "Disable Cheats".
    bool allowed(Hack const& hack);
    // Hack counts as cheating when it is on (or one of its cheat options differs from default).
    bool isCheating(Hack const& hack);

    // Cheats may be used at all (Auto Safe Mode on, Disable Cheats off, ruleset allows them).
    // Modules with cheat *options* must check this before applying them.
    bool cheatsPermitted();

    bool cheatsActive();   // any cheat active right now
    bool attemptTainted(); // a cheat was used at some point during this attempt
    // True when progress, stats and completions must NOT be saved.
    bool shouldProtect();

    void onCheatChanged(Hack const& hack);
    void onAttemptStart();
    void notifyBlocked(); // shows the Safe Mode popup (if enabled), once per attempt

    // Whether the last level completion was kept from being saved (for the end screen).
    void setCompletionProtected(bool value);
    bool completionProtected();

    void registerHacks();
}
