// "Keybinds" window: pick a hack, press a key, list / remove binds.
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

static std::string s_target; // hack chosen in "Choose Hack to Set"

static bool bindable(Hack const& h) {
    return h.type == HackType::Toggle || h.type == HackType::Button || h.type == HackType::Value;
}

static void drawChooseHack() {
    auto current = Registry::find(s_target);
    auto preview = current ? gui::displayName(*current) : std::string("Choose Hack to Set");
    if (ImGui::BeginCombo("##bind-target", preview.c_str(), ImGuiComboFlags_HeightLarge)) {
        static std::string filter;
        if (ImGui::IsWindowAppearing()) {
            filter.clear();
            ImGui::SetKeyboardFocusHere();
        }
        ImGui::SetNextItemWidth(-1);
        ImGui::InputTextWithHint("##bind-filter", tr("ui.search").c_str(), &filter);
        for (auto& h : Registry::all()) {
            if (!bindable(h) || !gui::matchesSearch(h, filter)) continue;
            auto label = fmt::format("{}##{}", gui::displayName(h), h.id);
            if (ImGui::Selectable(label.c_str(), h.id == s_target)) s_target = h.id;
        }
        ImGui::EndCombo();
    }
}

static void drawChooseKey() {
    bool capturing = keybinds::capturing() && keybinds::captureTarget() == s_target && !s_target.empty();
    std::string label;
    if (capturing) label = tr("ui.keybind.press");
    else if (s_target.empty()) label = "Choose Keybind";
    else label = fmt::format("Keybind: {}", keybinds::label(s_target));

    ImGui::BeginDisabled(s_target.empty());
    if (ImGui::Button(label.c_str(), { ImGui::CalcItemWidth(), ImGui::GetFrameHeight() })) {
        keybinds::beginCapture(s_target);
    }
    ImGui::EndDisabled();
}

static void drawRemoveAll() {
    static bool confirm = false;
    if (!confirm) {
        if (ImGui::Button(tr("hack.keybinds.remove", "Remove Keybinds").c_str(), { ImGui::CalcItemWidth(), ImGui::GetFrameHeight() })) {
            confirm = true;
        }
        return;
    }
    float half = ImGui::CalcItemWidth() * 0.5f;
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.95f, 0.3f, 0.3f, 1.f));
    if (ImGui::Button("Confirm", { half, ImGui::GetFrameHeight() })) {
        keybinds::clearAll();
        confirm = false;
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();
    if (ImGui::Button("Cancel", { half, ImGui::GetFrameHeight() })) confirm = false;
}

$execute {
    Registry::custom("keybinds.target", "Choose Hack to Set", cat::Keybinds, drawChooseHack)
        .desc("Pick a hack, then press \"Choose Keybind\". You can also right-click any hack.");
    Registry::custom("keybinds.choose", "Choose Keybind", cat::Keybinds, drawChooseKey);
    Registry::button("keybinds.view", "View Keybinds", cat::Keybinds, [] { gui::showKeybindList(); });
    Registry::custom("keybinds.remove", "Remove Keybinds", cat::Keybinds, drawRemoveAll)
        .desc("Removes every keybind except the menu key.");
    Registry::toggle("keybinds.disable-editor", "Disable in Editor", cat::Keybinds)
        .desc("Keybinds do nothing while you are in the level editor.");
}
