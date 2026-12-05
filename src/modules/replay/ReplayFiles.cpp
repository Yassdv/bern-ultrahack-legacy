// Replay files: name, list, load, save, auto-save, clear & new, delete, convert, open folder.
// Files live in <save dir>/replays as .gdr (GDR v1, MessagePack) or .json (same fields, readable).
#include "Replay.hpp"
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>
#include <algorithm>
#include <cctype>
#include <chrono>

using namespace geode::prelude;
using namespace bern;

static std::vector<std::filesystem::path> s_files;
static std::filesystem::path s_selected;
static HackRef s_autosave("replay.autosave");

static void notify(std::string const& text, bool ok = true) {
    Notification::create(text, ok ? NotificationIcon::Success : NotificationIcon::Error)->show();
}

// keep names safe to use as file names
static std::string cleanName(std::string const& name) {
    std::string out;
    for (char c : name) {
        if (std::isalnum(static_cast<unsigned char>(c)) || c == ' ' || c == '-' || c == '_') out += c;
        if (out.size() >= 48) break;
    }
    auto first = out.find_first_not_of(' ');
    if (first == std::string::npos) return "";
    return out.substr(first, out.find_last_not_of(' ') - first + 1);
}

static void setName(std::string const& name) {
    replay::fileName() = name;
    Mod::get()->setSavedValue("replay-name", name);
}

static bool isReplayFile(std::filesystem::path const& path) {
    auto ext = path.extension();
    return ext == ".gdr" || ext == ".json";
}

static void scan() {
    s_files.clear();
    std::error_code ec;
    for (auto& entry : std::filesystem::directory_iterator(replay::folder(), ec)) {
        if (entry.is_regular_file() && isReplayFile(entry.path())) s_files.push_back(entry.path());
    }
    std::sort(s_files.begin(), s_files.end());
    if (std::find(s_files.begin(), s_files.end(), s_selected) == s_files.end()) s_selected.clear();
}

// selected file, or the file matching the current name
static std::filesystem::path targetFile() {
    if (!s_selected.empty()) return s_selected;
    for (bool gdr : { true, false }) {
        auto path = replay::pathFor(replay::fileName(), gdr);
        std::error_code ec;
        if (std::filesystem::exists(path, ec)) return path;
    }
    return {};
}

static void saveTo(std::filesystem::path const& path, bool quiet = false) {
    auto& replay = replay::current();
    if (replay.inputs.empty()) {
        if (!quiet) notify("Nothing to save: the replay is empty", false);
        return;
    }
    auto res = replay::save(replay, path);
    if (res.isErr()) return notify(fmt::format("Could not save: {}", res.unwrapErr()), false);
    scan();
    notify(fmt::format("Saved {} ({} inputs)", path.filename().string(), replay.inputs.size()));
}

static void saveCurrent() {
    auto name = cleanName(replay::fileName());
    if (name.empty()) return notify("Enter a replay name", false);
    setName(name);
    saveTo(replay::pathFor(name, replay::useGdr()));
}

static void loadFile(std::filesystem::path const& path) {
    if (path.empty()) return notify("Select a replay first", false);
    auto res = replay::load(path);
    if (res.isErr()) return notify(fmt::format("Could not load: {}", res.unwrapErr()), false);
    replay::current() = std::move(res).unwrap();
    setName(path.stem().string());
    notify(fmt::format("Loaded {} ({} inputs)", path.filename().string(), replay::current().inputs.size()));
}

static void convertSelected() {
    auto path = targetFile();
    if (path.empty()) return notify("Select a replay first", false);
    auto res = replay::load(path);
    if (res.isErr()) return notify(fmt::format("Could not read: {}", res.unwrapErr()), false);
    auto out = path;
    out.replace_extension(path.extension() == ".gdr" ? ".json" : ".gdr");
    auto saved = replay::save(res.unwrap(), out);
    if (saved.isErr()) return notify(fmt::format("Could not convert: {}", saved.unwrapErr()), false);
    scan();
    notify(fmt::format("Converted to {}", out.filename().string()));
}

static void clearAndNew() {
    auto doIt = [] {
        replay::current().clear();
        // first free "replay N" name
        std::string name;
        for (int i = 1;; ++i) {
            name = fmt::format("replay {}", i);
            std::error_code ec;
            if (!std::filesystem::exists(replay::pathFor(name, true), ec) &&
                !std::filesystem::exists(replay::pathFor(name, false), ec)) break;
        }
        setName(name);
        s_selected.clear();
        notify(fmt::format("New replay \"{}\"", name));
    };
    if (replay::current().inputs.empty()) return doIt();
    createQuickPopup("Clear & New", "Clear the current replay? Unsaved inputs are lost.", "Cancel", "Clear",
        [doIt](FLAlertLayer*, bool clear) { if (clear) doIt(); });
}

static void drawName() {
    auto& name = replay::fileName();
    if (ImGui::InputTextWithHint("##replay-name", "Replay name", &name)) {
        Mod::get()->setSavedValue("replay-name", name);
        s_selected.clear();
    }
}

static void drawList() {
    // re-read the folder now and then so files dropped in by hand show up
    static auto lastScan = std::chrono::steady_clock::time_point{};
    auto now = std::chrono::steady_clock::now();
    if (now - lastScan > std::chrono::seconds(2)) {
        lastScan = now;
        scan();
    }

    float rows = static_cast<float>(std::clamp<size_t>(s_files.size(), 1, 6));
    ImVec2 size{ ImGui::CalcItemWidth(), ImGui::GetTextLineHeightWithSpacing() * rows + ImGui::GetStyle().FramePadding.y * 2 };
    if (ImGui::BeginListBox("##replays", size)) {
        if (s_files.empty()) ImGui::TextDisabled("No replays yet");
        for (auto& path : s_files) {
            auto label = path.filename().string();
            if (ImGui::Selectable(label.c_str(), path == s_selected, ImGuiSelectableFlags_AllowDoubleClick)) {
                s_selected = path;
                setName(path.stem().string());
                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) loadFile(path);
            }
        }
        ImGui::EndListBox();
    }
}

static void drawDelete() {
    static bool confirm = false;
    float width = ImGui::CalcItemWidth();
    auto path = targetFile();
    ImGui::BeginDisabled(path.empty());
    if (!confirm) {
        if (ImGui::Button("Delete", { width, ImGui::GetFrameHeight() })) confirm = true;
    } else {
        float half = (width - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.95f, 0.3f, 0.3f, 1.f));
        if (ImGui::Button("Confirm", { half, ImGui::GetFrameHeight() })) {
            std::error_code ec;
            std::filesystem::remove(path, ec);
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
    Registry::custom("replay.name", "Filename", cat::Replay, drawName)
        .desc("Name used by Save and Auto-save (no extension).");
    Registry::custom("replay.list", "Replays", cat::Replay, drawList)
        .desc("Double-click a replay to load it.");
    Registry::button("replay.load", "Load", cat::Replay, [] { loadFile(targetFile()); })
        .desc("Loads the selected replay (or the one with this name).");
    Registry::button("replay.save", "Save", cat::Replay, saveCurrent)
        .desc("Saves the current replay under the name above.")
        .comboOpt("format", "Format", { ".gdr (GDR, smaller)", ".json (readable)" }, 0);
    Registry::toggle("replay.autosave", "Auto-save", cat::Replay).def(true)
        .desc("Saves the replay when you complete the level while recording.")
        .toggleOpt("quit", "Also when leaving the level", false);
    Registry::button("replay.clear", "Clear & New", cat::Replay, clearAndNew)
        .desc("Empties the current replay and picks a new free name.");
    Registry::custom("replay.delete", "Delete", cat::Replay, drawDelete)
        .desc("Deletes the selected replay file.");
    Registry::button("replay.convert", "Convert (.gdr <-> .json)", cat::Replay, convertSelected)
        .desc("Writes a copy of the selected replay in the other format.");
    Registry::button("replay.folder", "Open Folder", cat::Replay, [] {
        std::error_code ec;
        std::filesystem::create_directories(replay::folder(), ec);
        file::openFolder(replay::folder());
    });
}

static void autoSave() {
    auto name = cleanName(replay::fileName());
    if (name.empty()) name = "autosave";
    setName(name);
    saveTo(replay::pathFor(name, replay::useGdr()), true);
}

class $modify(ReplayFilesPlayLayer, PlayLayer) {
    void levelComplete() {
        PlayLayer::levelComplete();
        if (s_autosave && replay::recording()) autoSave();
    }

    void onQuit() {
        if (s_autosave && s_autosave->optBool("quit") && replay::recording()) autoSave();
        PlayLayer::onQuit();
    }
};
