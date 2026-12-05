// Rows of the main window: search, language, theme, scale, animations, menu key, layout.
#include <core/Registry.hpp>
#include <core/Keybinds.hpp>
#include <core/I18n.hpp>
#include <gui/Menu.hpp>
#include <gui/Theme.hpp>

#include <Geode/Geode.hpp>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

using namespace geode::prelude;
using namespace bern;

static HackRef s_search("menu.search");

static void drawSearch() {
    auto hack = s_search.get();
    if (!hack) return;
    auto opt = hack->option("auto-select");
    auto const& autoLabel = tr("hack.menu.auto-select", "Auto-Select");
    float pad = ImGui::GetStyle().FramePadding.x;
    float autoW = ImGui::CalcTextSize(autoLabel.c_str()).x + pad * 2;
    float total = ImGui::CalcItemWidth();

    ImGui::SetNextItemWidth(std::max(40.f, total - autoW));
    if (gui::consumeFocusSearch()) ImGui::SetKeyboardFocusHere();
    ImGui::InputTextWithHint("##search", tr("ui.search").c_str(), &gui::searchQuery(),
        ImGuiInputTextFlags_AutoSelectAll | ImGuiInputTextFlags_EscapeClearsAll);

    ImGui::SameLine();
    bool on = opt && opt->vBool;
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_Text, on ? theme::accent() : ImGui::GetStyle().Colors[ImGuiCol_TextDisabled]);
    if (ImGui::Button(autoLabel.c_str(), { autoW, ImGui::GetFrameHeight() }) && opt) {
        opt->vBool = !opt->vBool;
        Registry::optionChanged(*hack);
    }
    ImGui::PopStyleColor(2);
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal)) {
        ImGui::SetTooltip("Focus the search box when the menu opens");
    }
}

static void drawLanguage() {
    auto const& langs = i18n::languages();
    int current = i18n::current();
    auto preview = fmt::format("{}: {}", tr("hack.menu.language", "Language"), langs[current].code);
    if (ImGui::BeginCombo("##language", preview.c_str())) {
        for (size_t i = 0; i < langs.size(); ++i) {
            if (ImGui::Selectable(langs[i].name.c_str(), static_cast<int>(i) == current)) i18n::set(static_cast<int>(i));
        }
        ImGui::EndCombo();
    }
}

static void drawMenuKey() {
    bool capturing = keybinds::capturing() && keybinds::captureTarget() == keybinds::MenuId;
    auto label = capturing
        ? tr("ui.keybind.press")
        : fmt::format("Menu Key: {}", keybinds::label(keybinds::MenuId));
    if (ImGui::Button(label.c_str(), { ImGui::CalcItemWidth(), ImGui::GetFrameHeight() })) {
        keybinds::beginCapture(keybinds::MenuId);
    }
}

static void drawResetAll() {
    static bool confirm = false;
    if (!confirm) {
        if (ImGui::Button("Reset all settings")) confirm = true;
        return;
    }
    ImGui::TextColored({ 0.95f, 0.3f, 0.3f, 1.f }, "Reset every hack?");
    if (ImGui::Button("Yes")) {
        Registry::resetAll();
        confirm = false;
    }
    ImGui::SameLine();
    if (ImGui::Button("No")) confirm = false;
}

$execute {
    Registry::custom("menu.search", "Search", cat::Menu, drawSearch)
        .desc("Search every hack. Loose matching: \"nclp\" finds Noclip.")
        .toggleOpt("auto-select", "Auto-Select", true);
    Registry::custom("menu.language", "Language", cat::Menu, drawLanguage);
    theme::registerHacks();
    Registry::value("menu.animations", "Animations", cat::Menu, 250.f, 0.f, 1000.f, "%.0fms")
        .desc("Open / close animation length. 0 = instant.");
    Registry::custom("menu.key", "Menu Key", cat::Menu, drawMenuKey)
        .desc("Key that opens and closes the menu (Tab by default).");
    Registry::button("menu.sort", "Sort Interface", cat::Menu, [] { gui::sortWindows(); })
        .desc("Places every window in columns across the screen.");
    Registry::toggle("menu.pause-level", "Pause Level on Open", cat::Menu).def(true)
        .desc("Opening the menu during a level pauses it, so you don't die while changing settings.");
    Registry::toggle("menu.dim", "Dim Background", cat::Menu)
        .desc("Darkens the game behind the menu so the windows are easier to read.")
        .floatOpt("amount", "Amount", 0.45f, 0.1f, 0.9f);
    Registry::custom("menu.misc", "Miscellaneous", cat::Menu, nullptr)
        .desc("Menu behaviour.")
        .toggleOpt("sort-alpha", "Sort hacks alphabetically", false)
        .toggleOpt("auto-layout", "Arrange windows automatically (resize, collapse, search)", true)
        .toggleOpt("auto-width", "Fit window width to the screen", true)
        .toggleOpt("show-binds", "Show keybinds next to hacks", true)
        .toggleOpt("cheat-markers", "Mark cheats with a red dot", true)
        .toggleOpt("block-input", "Block game clicks while the menu is open", false)
        .onChange([](Hack&) { gui::requestSort(); })
        .popupExtra(drawResetAll);
}
