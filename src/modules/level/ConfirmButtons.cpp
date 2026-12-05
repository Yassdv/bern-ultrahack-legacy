// Asks for confirmation before the pause menu buttons that throw away your run.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.confirm");
static bool s_confirmed = false;

$execute {
    Registry::toggle("level.confirm", "Confirm Buttons", cat::Level)
        .desc("Asks \"are you sure?\" before the chosen pause menu buttons.")
        .toggleOpt("exit", "Exit", true)
        .toggleOpt("full-reset", "Full Reset", true)
        .toggleOpt("reset", "Reset", false)
        .toggleOpt("normal", "Normal Mode", false)
        .toggleOpt("practice", "Practice Mode", false);
}

static bool needsConfirm(char const* option) {
    return !s_confirmed && s_hack && s_hack->optBool(option);
}

// Shows the popup; `action` runs the button again, this time without asking.
template <class F>
static void ask(char const* what, F&& action) {
    createQuickPopup("Confirm", fmt::format("Do you really want to <cy>{}</c>?", what), "Cancel", "Yes",
        [action = std::forward<F>(action)](FLAlertLayer*, bool yes) mutable {
            if (!yes) return;
            s_confirmed = true;
            action();
            s_confirmed = false;
        });
}

class $modify(ConfirmPauseLayer, PauseLayer) {
    void onQuit(CCObject* sender) {
        if (needsConfirm("exit")) return ask("exit the level", [this, sender] { this->onQuit(sender); });
        PauseLayer::onQuit(sender);
    }
    void onRestartFull(CCObject* sender) {
        if (needsConfirm("full-reset")) return ask("fully restart", [this, sender] { this->onRestartFull(sender); });
        PauseLayer::onRestartFull(sender);
    }
    void onRestart(CCObject* sender) {
        if (needsConfirm("reset")) return ask("restart", [this, sender] { this->onRestart(sender); });
        PauseLayer::onRestart(sender);
    }
    void onNormalMode(CCObject* sender) {
        if (needsConfirm("normal")) return ask("leave practice mode", [this, sender] { this->onNormalMode(sender); });
        PauseLayer::onNormalMode(sender);
    }
    void onPracticeMode(CCObject* sender) {
        if (needsConfirm("practice")) return ask("enter practice mode", [this, sender] { this->onPracticeMode(sender); });
        PauseLayer::onPracticeMode(sender);
    }
};
