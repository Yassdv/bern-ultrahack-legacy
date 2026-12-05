// Profiles: save every hack setting (and optionally keybinds) under a name, load it back,
// share it as text through the clipboard. Stored as JSON in <save dir>/profiles.
#include <core/Registry.hpp>
#include <core/Keybinds.hpp>
#include <core/SafeMode.hpp>

#include <Geode/Geode.hpp>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>
#include <algorithm>
#include <cctype>
#include <chrono>

using namespace geode::prelude;
using namespace bern;

static std::string s_name;
static std::vector<std::string> s_profiles;
static std::string s_selected;
static HackRef s_withBinds("profiles.keybinds");

static std::filesystem::path profileDir() {
    return Mod::get()->getSaveDir() / "profiles";
}

// keep names safe to use as file names
static std::string cleanName(std::string const& name) {
    std::string out;
    for (char c : name) {
        if (std::isalnum(static_cast<unsigned char>(c)) || c == ' ' || c == '-' || c == '_') out += c;
        if (out.size() >= 32) break;
    }
    auto first = out.find_first_not_of(' ');
    if (first == std::string::npos) return "";
    return out.substr(first, out.find_last_not_of(' ') - first + 1);
}

static void scan() {
    s_profiles.clear();
    std::error_code ec;
    for (auto& entry : std::filesystem::directory_iterator(profileDir(), ec)) {
        if (entry.path().extension() == ".json") s_profiles.push_back(entry.path().stem().string());
    }
    std::sort(s_profiles.begin(), s_profiles.end());
    if (std::find(s_profiles.begin(), s_profiles.end(), s_selected) == s_profiles.end()) s_selected.clear();
}

static matjson::Value currentState(std::string const& name) {
    auto root = matjson::Value::object();
    root["name"] = name;
    root["version"] = 1;
    root["hacks"] = Registry::snapshot();
    if (s_withBinds) {
        auto binds = matjson::Value::object();
        for (auto& [id, bind] : keybinds::list()) binds[id] = bind.toString();
        root["keybinds"] = binds;
    }
    return root;
}

static bool writeProfile(std::string const& name, matjson::Value const& json) {
    std::error_code ec;
    std::filesystem::create_directories(profileDir(), ec);
    return file::writeString(profileDir() / (name + ".json"), json.dump()).isOk();
}

static void applyState(matjson::Value const& json) {
    Registry::apply(json["hacks"]);
    auto const& binds = json["keybinds"];
    if (s_withBinds && binds.isObject()) {
        keybinds::clearAll();
        for (auto& entry : binds) {
            auto key = entry.getKey();
            auto str = entry.asString();
            if (!key || !str.isOk()) continue;
            if (auto bind = Keybind::fromString(str.unwrap()); bind.isOk()) keybinds::set(*key, bind.unwrap());
        }
    }
    // a profile can turn cheats on: let Safe Mode know
    if (!Registry::all().empty()) safe::onCheatChanged(Registry::all().front());
    Registry::save();
}

static void notify(std::string const& text, bool ok = true) {
    Notification::create(text, ok ? NotificationIcon::Success : NotificationIcon::Error)->show();
}

static void saveProfile() {
    auto name = cleanName(s_name);
    if (name.empty()) return notify("Enter a profile name", false);
    if (!writeProfile(name, currentState(name))) return notify("Could not save the profile", false);
    s_selected = name;
    scan();
    notify(fmt::format("Profile \"{}\" saved", name));
}

static std::optional<matjson::Value> readProfile(std::string const& name) {
    auto text = file::readString(profileDir() / (name + ".json"));
    if (!text.isOk()) return std::nullopt;
    auto json = matjson::parse(text.unwrap());
    if (!json.isOk() || !json.unwrap().isObject()) return std::nullopt;
    return json.unwrap();
}

static void loadSelected() {
    if (s_selected.empty()) return notify("Select a profile first", false);
    auto json = readProfile(s_selected);
    if (!json) return notify("This profile is invalid", false);
    applyState(*json);
    notify(fmt::format("Profile \"{}\" loaded", s_selected));
}

static void copySelected() {
    if (s_selected.empty()) return notify("Select a profile first", false);
    auto json = readProfile(s_selected);
    if (!json || !clipboard::write(json->dump(matjson::NO_INDENTATION))) return notify("Could not copy the profile", false);
    notify("Profile copied to the clipboard");
}

static void importClipboard() {
    auto json = matjson::parse(clipboard::read());
    if (!json.isOk() || !json.unwrap().isObject() || !json.unwrap().contains("hacks")) {
        return notify("The clipboard doesn't contain a profile", false);
    }
    auto value = json.unwrap();
    auto name = cleanName(value["name"].asString().unwrapOr("Imported"));
    if (name.empty()) name = "Imported";
    // never overwrite an existing profile
    auto base = name;
    for (int i = 2; std::filesystem::exists(profileDir() / (name + ".json")); ++i) name = fmt::format("{} {}", base, i);
    value["name"] = name;
    if (!writeProfile(name, value)) return notify("Could not save the profile", false);
    s_selected = name;
    scan();
    notify(fmt::format("Imported \"{}\"", name));
}

static void drawSave() {
    float button = ImGui::CalcTextSize("Save").x + ImGui::GetStyle().FramePadding.x * 2;
    ImGui::SetNextItemWidth(ImGui::CalcItemWidth() - button - ImGui::GetStyle().ItemSpacing.x);
    bool enter = ImGui::InputTextWithHint("##profile-name", "Profile name", &s_name, ImGuiInputTextFlags_EnterReturnsTrue);
    ImGui::SameLine();
    if (ImGui::Button("Save") || enter) saveProfile();
}

static void drawList() {
    // re-read the folder now and then so files dropped in by hand show up
    static auto lastScan = std::chrono::steady_clock::time_point{};
    auto now = std::chrono::steady_clock::now();
    if (now - lastScan > std::chrono::seconds(2)) {
        lastScan = now;
        scan();
    }

    float rows = static_cast<float>(std::clamp<size_t>(s_profiles.size(), 1, 6));
    ImVec2 size{ ImGui::CalcItemWidth(), ImGui::GetTextLineHeightWithSpacing() * rows + ImGui::GetStyle().FramePadding.y * 2 };
    if (ImGui::BeginListBox("##profiles", size)) {
        if (s_profiles.empty()) ImGui::TextDisabled("No profiles yet");
        for (auto& name : s_profiles) {
            if (ImGui::Selectable(name.c_str(), name == s_selected, ImGuiSelectableFlags_AllowDoubleClick)) {
                s_selected = name;
                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) loadSelected();
            }
        }
        ImGui::EndListBox();
    }
}

static void drawDelete() {
    static bool confirm = false;
    float width = ImGui::CalcItemWidth();
    ImGui::BeginDisabled(s_selected.empty());
    if (!confirm) {
        if (ImGui::Button("Delete Selected", { width, ImGui::GetFrameHeight() })) confirm = true;
    } else {
        float half = (width - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.95f, 0.3f, 0.3f, 1.f));
        if (ImGui::Button("Confirm", { half, ImGui::GetFrameHeight() })) {
            std::error_code ec;
            std::filesystem::remove(profileDir() / (s_selected + ".json"), ec);
            s_selected.clear();
            scan();
            confirm = false;
        }
        ImGui::PopStyleColor();
        ImGui::SameLine();
        if (ImGui::Button("Cancel", { half, ImGui::GetFrameHeight() })) confirm = false;
    }
    ImGui::EndDisabled();
}

$execute {
    Registry::custom("profiles.save", "Save Profile", cat::Profiles, drawSave)
        .desc("Saves every hack and its settings under this name. Same name = overwrite.");
    Registry::custom("profiles.list", "Profiles", cat::Profiles, drawList)
        .desc("Double-click a profile to load it.");
    Registry::button("profiles.load", "Load Selected", cat::Profiles, loadSelected);
    Registry::custom("profiles.delete", "Delete Selected", cat::Profiles, drawDelete);
    Registry::button("profiles.copy", "Copy to Clipboard", cat::Profiles, copySelected)
        .desc("Share the selected profile as text.");
    Registry::button("profiles.import", "Import from Clipboard", cat::Profiles, importClipboard)
        .desc("Adds a profile someone shared with you.");
    Registry::button("profiles.folder", "Open Folder", cat::Profiles, [] {
        std::error_code ec;
        std::filesystem::create_directories(profileDir(), ec);
        file::openFolder(profileDir());
    });
    Registry::toggle("profiles.keybinds", "Include Keybinds", cat::Profiles).def(true)
        .desc("Profiles also save and restore your keybinds.");
}
