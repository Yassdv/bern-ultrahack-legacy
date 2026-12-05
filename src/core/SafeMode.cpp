#include "SafeMode.hpp"
#include "Registry.hpp"
#include "I18n.hpp"

#include <Geode/Geode.hpp>
#include <imgui.h>
#include <algorithm>

using namespace geode::prelude;

namespace bern::safe {
    static std::vector<Ruleset> s_rulesets;
    static int s_current = 0;
    static bool s_tainted = false;
    static bool s_notified = false;
    static bool s_completionProtected = false;

    static HackRef s_disableCheats("safety.disable-cheats");
    static HackRef s_autoSafe("safety.auto-safe");
    static HackRef s_forceSafe("safety.safe-mode");
    static HackRef s_popup("safety.popup");

    static std::filesystem::path rulesetDir() {
        return Mod::get()->getConfigDir() / "rulesets";
    }

    static void writeExample() {
        auto dir = rulesetDir();
        std::error_code ec;
        std::filesystem::create_directories(dir, ec);
        auto path = dir / "example.json";
        if (std::filesystem::exists(path, ec)) return;
        auto obj = matjson::Value::object();
        obj["name"] = "Example (no noclip)";
        obj["noCheats"] = false;
        obj["deny"] = std::vector<matjson::Value>{ "level.noclip" };
        obj["allow"] = matjson::Value::array();
        (void) file::writeString(path, obj.dump());
    }

    void reloadRulesets() {
        auto selected = s_rulesets.empty()
            ? Mod::get()->getSavedValue<std::string>("ruleset", "Standard")
            : s_rulesets[s_current].name;

        if (selected == "MegaHack Legit") selected = "Strict Legit"; // renamed in v1.3.0
        s_rulesets = rules::builtins();

        writeExample();
        std::error_code ec;
        for (auto& entry : std::filesystem::directory_iterator(rulesetDir(), ec)) {
            if (entry.path().extension() != ".json") continue;
            auto text = file::readString(entry.path());
            if (!text.isOk()) continue;
            auto json = matjson::parse(text.unwrap());
            if (!json.isOk()) {
                log::warn("Invalid ruleset {}", entry.path().string());
                continue;
            }
            auto r = rules::parse(json.unwrap(), entry.path().stem().string());
            if (!r) continue;
            s_rulesets.push_back(std::move(*r));
        }

        s_current = 0;
        for (size_t i = 0; i < s_rulesets.size(); ++i) {
            if (s_rulesets[i].name == selected) s_current = static_cast<int>(i);
        }
    }

    std::vector<Ruleset> const& rulesets() {
        if (s_rulesets.empty()) reloadRulesets();
        return s_rulesets;
    }

    int currentRuleset() {
        rulesets();
        return s_current;
    }

    void setRuleset(int index) {
        if (index < 0 || index >= static_cast<int>(rulesets().size())) return;
        s_current = index;
        Mod::get()->setSavedValue("ruleset", s_rulesets[index].name);
    }

    bool cheatsPermitted() {
        return rules::cheatsPermitted(rulesets()[s_current], {
            .disableCheats = static_cast<bool>(s_disableCheats),
            .autoSafe = !s_autoSafe.get() || s_autoSafe->enabled,
        });
    }

    bool allowed(Hack const& hack) {
        return rules::allowed(rulesets()[s_current], hack, cheatsPermitted());
    }

    bool isCheating(Hack const& hack) {
        return rules::isCheating(rulesets()[s_current], hack, cheatsPermitted());
    }

    bool cheatsActive() {
        auto& all = Registry::all();
        return std::any_of(all.begin(), all.end(), [](Hack const& h) { return isCheating(h); });
    }

    bool attemptTainted() {
        return s_tainted;
    }

    bool shouldProtect() {
        return s_forceSafe || s_tainted || cheatsActive();
    }

    void onCheatChanged(Hack const&) {
        if (!PlayLayer::get()) return;
        if (cheatsActive()) {
            if (!s_tainted && s_popup) {
                Notification::create(tr("safe.enabled"), NotificationIcon::Warning)->show();
            }
            s_tainted = true;
        }
    }

    void onAttemptStart() {
        s_tainted = cheatsActive();
        s_notified = false;
    }

    void notifyBlocked() {
        if (s_notified || !s_popup) return;
        s_notified = true;
        Notification::create(tr("safe.blocked"), NotificationIcon::Info)->show();
    }

    void setCompletionProtected(bool value) { s_completionProtected = value; }
    bool completionProtected() { return s_completionProtected; }

    static void drawRuleset() {
        auto const& list = rulesets();
        int current = currentRuleset();
        auto preview = fmt::format("Ruleset: {}", list[current].name);
        if (ImGui::BeginCombo("##ruleset", preview.c_str())) {
            for (size_t i = 0; i < list.size(); ++i) {
                bool selected = static_cast<int>(i) == current;
                if (ImGui::Selectable(list[i].name.c_str(), selected)) setRuleset(static_cast<int>(i));
            }
            ImGui::Separator();
            if (ImGui::Selectable("Reload rulesets")) reloadRulesets();
            if (ImGui::Selectable("Open rulesets folder")) file::openFolder(rulesetDir());
            ImGui::EndCombo();
        }
    }

    void registerHacks() {
        Registry::custom("safety.ruleset", "Ruleset", cat::Safety, drawRuleset)
            .desc("Presets of allowed / forbidden hacks. Add your own as JSON in the rulesets folder.");
        Registry::toggle("safety.disable-cheats", "Disable Cheats", cat::Safety)
            .desc("Turns every cheat off at once without losing their settings.");
        Registry::toggle("safety.auto-safe", "Auto Safe Mode", cat::Safety).def(true)
            .desc("Blocks saving progress, stats and completions as soon as a cheat is used. Turning it off also turns cheats off.");
        Registry::toggle("safety.safe-mode", "Safe Mode", cat::Safety)
            .desc("Always block saving progress, even without cheats.");
        Registry::toggle("safety.popup", "Safe Mode Popup", cat::Safety).def(true)
            .desc("Show a notification when Safe Mode kicks in.");
    }
}

