// One row per hack, in the Bern style: rounded hover, a small switch on the right for toggles,
// three dots when the hack has options.
#include "Menu.hpp"
#include "Theme.hpp"

#include <core/Registry.hpp>
#include <core/SafeMode.hpp>
#include <core/Keybinds.hpp>
#include <core/I18n.hpp>

#include <Geode/Geode.hpp>
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>
#include <algorithm>
#include <cctype>

using namespace geode::prelude;

namespace bern::gui {
    static HackRef s_misc("menu.misc");
    static const ImVec4 CheatColor = { 0.95f, 0.30f, 0.30f, 1.f };

    std::string displayName(Hack const& hack) {
        return tr("hack." + hack.id, hack.name);
    }

    static std::string lower(std::string_view s) {
        std::string out(s);
        std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) { return std::tolower(c); });
        return out;
    }

    // substring first, then a loose "letters in order" match (e.g. "nclp" -> "Noclip")
    static bool fuzzy(std::string const& text, std::string const& query) {
        if (text.find(query) != std::string::npos) return true;
        if (query.size() < 3) return false;
        size_t i = 0;
        for (char c : text) {
            if (c == query[i] && ++i == query.size()) return true;
        }
        return false;
    }

    bool matchesSearch(Hack const& hack, std::string_view query) {
        if (query.empty()) return true;
        auto q = lower(query);
        return fuzzy(lower(displayName(hack)), q) || fuzzy(lower(hack.name), q) || fuzzy(lower(hack.id), q);
    }

    static bool miscOpt(std::string_view key, bool fallback) {
        auto h = s_misc.get();
        auto o = h ? h->option(key) : nullptr;
        return o ? o->vBool : fallback;
    }

    static bool canBind(Hack const& hack) {
        return hack.type == HackType::Toggle || hack.type == HackType::Button || hack.type == HackType::Value;
    }

    static bool hasPopup(Hack const& hack) {
        return !hack.options.empty() || canBind(hack) || hack.popupExtra || !hack.desc.empty();
    }

    static void resetHack(Hack& hack) {
        hack.enabled = hack.defEnabled;
        hack.value = hack.defValue;
        for (auto& o : hack.options) {
            o.vBool = o.defBool;
            o.vNum = o.defNum;
            o.vText = o.defText;
        }
        Registry::optionChanged(hack);
    }

    static ImVec4 unpack(float rgb) {
        auto v = static_cast<uint32_t>(rgb);
        return { ((v >> 16) & 0xFF) / 255.f, ((v >> 8) & 0xFF) / 255.f, (v & 0xFF) / 255.f, 1.f };
    }

    static float pack(float const* c) {
        auto b = [](float f) { return static_cast<uint32_t>(std::clamp(f, 0.f, 1.f) * 255.f + 0.5f); };
        return static_cast<float>((b(c[0]) << 16) | (b(c[1]) << 8) | b(c[2]));
    }

    static bool optionWidget(Option& o) {
        bool changed = false;
        auto label = o.name + "##" + o.key;
        switch (o.type) {
            case OptionType::Toggle:
                changed = ImGui::Checkbox(label.c_str(), &o.vBool);
                break;
            case OptionType::Float:
                changed = ImGui::SliderFloat(label.c_str(), &o.vNum, o.min, o.max, o.format, ImGuiSliderFlags_AlwaysClamp);
                break;
            case OptionType::Int: {
                int v = static_cast<int>(o.vNum);
                if (ImGui::SliderInt(label.c_str(), &v, static_cast<int>(o.min), static_cast<int>(o.max), "%d", ImGuiSliderFlags_AlwaysClamp)) {
                    o.vNum = static_cast<float>(v);
                    changed = true;
                }
                break;
            }
            case OptionType::Combo: {
                int v = std::clamp(static_cast<int>(o.vNum), 0, std::max(0, static_cast<int>(o.choices.size()) - 1));
                if (ImGui::BeginCombo(label.c_str(), o.choices.empty() ? "" : o.choices[v].c_str())) {
                    for (size_t i = 0; i < o.choices.size(); ++i) {
                        if (ImGui::Selectable(o.choices[i].c_str(), static_cast<int>(i) == v)) {
                            o.vNum = static_cast<float>(i);
                            changed = true;
                        }
                    }
                    ImGui::EndCombo();
                }
                break;
            }
            case OptionType::Text:
                changed = ImGui::InputText(label.c_str(), &o.vText);
                break;
            case OptionType::Color: {
                auto c = unpack(o.vNum);
                float rgb[3] = { c.x, c.y, c.z };
                if (ImGui::ColorEdit3(label.c_str(), rgb, ImGuiColorEditFlags_NoInputs)) {
                    o.vNum = pack(rgb);
                    changed = true;
                }
                break;
            }
        }
        if (o.isCheat) {
            ImGui::SameLine();
            ImGui::TextColored(CheatColor, "(cheat)");
        }
        return changed;
    }

    static void keybindWidget(Hack& hack) {
        bool capturing = keybinds::capturing() && keybinds::captureTarget() == hack.id;
        ImGui::TextUnformatted(tr("ui.keybind").c_str());
        ImGui::SameLine();
        if (capturing) {
            ImGui::TextColored(theme::accent(), "%s", tr("ui.keybind.press").c_str());
            return;
        }
        ImGui::TextDisabled("%s", keybinds::label(hack.id).c_str());
        if (ImGui::Button(tr("ui.keybind.set").c_str())) keybinds::beginCapture(hack.id);
        if (keybinds::get(hack.id)) {
            ImGui::SameLine();
            if (ImGui::Button(tr("ui.keybind.clear").c_str())) keybinds::clear(hack.id);
        }
    }

    static void popup(Hack& hack) {
        float sc = theme::scale();
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 10 * sc, 8 * sc });
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 6 * sc, 5 * sc });
        if (ImGui::BeginPopup("##popup")) {
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + 280 * sc);
            ImGui::TextColored(theme::accent(), "%s", displayName(hack).c_str());
            auto const& desc = tr("desc." + hack.id, hack.desc);
            if (!desc.empty()) ImGui::TextWrapped("%s", desc.c_str());
            if (hack.isCheat) ImGui::TextColored(CheatColor, "%s", tr("ui.cheat").c_str());
            if (!safe::allowed(hack)) ImGui::TextDisabled("%s", tr("ui.forbidden").c_str());
            ImGui::PopTextWrapPos();

            bool favourite = isFavourite(hack.id);
            if (ImGui::Checkbox(tr("ui.favourite").c_str(), &favourite)) setFavourite(hack.id, favourite);

            if (!hack.options.empty()) {
                ImGui::Separator();
                ImGui::PushItemWidth(170 * sc);
                bool changed = false;
                for (auto& o : hack.options) changed |= optionWidget(o);
                ImGui::PopItemWidth();
                if (changed) Registry::optionChanged(hack);
            }
            if (hack.popupExtra) {
                ImGui::Separator();
                hack.popupExtra();
            }
            if (canBind(hack)) {
                ImGui::Separator();
                keybindWidget(hack);
            }
            if (hack.type != HackType::Button && (hack.isOn() || !hack.options.empty())) {
                ImGui::Separator();
                if (ImGui::Button(tr("ui.reset").c_str())) resetHack(hack);
            }
            ImGui::EndPopup();
        }
        ImGui::PopStyleVar(2);
    }

    static void tooltip(Hack const& hack) {
        if (!ImGui::IsItemHovered(ImGuiHoveredFlags_DelayNormal | ImGuiHoveredFlags_AllowWhenDisabled)) return;
        auto const& desc = tr("desc." + hack.id, hack.desc);
        bool forbidden = !safe::allowed(hack);
        if (desc.empty() && !hack.isCheat && !forbidden) return;
        float sc = theme::scale();
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 8 * sc, 6 * sc });
        ImGui::BeginTooltip();
        ImGui::PushTextWrapPos(260 * sc);
        if (!desc.empty()) ImGui::TextUnformatted(desc.c_str());
        if (hack.isCheat) ImGui::TextColored(CheatColor, "%s", tr("ui.cheat").c_str());
        if (forbidden) ImGui::TextDisabled("%s", tr("ui.forbidden").c_str());
        ImGui::PopTextWrapPos();
        ImGui::EndTooltip();
        ImGui::PopStyleVar();
    }

    // Small on/off switch drawn at the right of toggle rows.
    static void drawSwitch(ImDrawList* dl, ImVec2 center, float sc, bool on, bool forbidden) {
        float w = 20.f * sc, h = 10.f * sc;
        ImVec2 min = { center.x - w * 0.5f, center.y - h * 0.5f }, max = { center.x + w * 0.5f, center.y + h * 0.5f };
        auto accent = theme::accent();
        ImU32 track = forbidden ? ImGui::GetColorU32(ImGuiCol_FrameBg)
            : on ? ImGui::GetColorU32(accent) : ImGui::GetColorU32(ImGuiCol_FrameBgActive);
        dl->AddRectFilled(min, max, track, h * 0.5f);
        float r = h * 0.5f - 2.f * sc;
        float x = on ? max.x - h * 0.5f : min.x + h * 0.5f;
        ImU32 knob = on ? IM_COL32(255, 255, 255, 255) : ImGui::GetColorU32(ImGuiCol_TextDisabled);
        dl->AddCircleFilled({ x, center.y }, r, knob);
    }

    // Row used by toggles, buttons and popup-only rows.
    static void clickableRow(Hack& hack) {
        float sc = theme::scale();
        float width = ImGui::GetContentRegionAvail().x;
        float height = ImGui::GetFrameHeight();
        bool isToggle = hack.type == HackType::Toggle;
        float switchZone = isToggle ? 30.f * sc : 4.f * sc;
        float dotsZone = 16.f * sc;
        bool forbidden = !safe::allowed(hack);
        bool on = isToggle && hack.enabled;
        bool popupOnly = hack.type == HackType::Custom;

        ImVec2 p = ImGui::GetCursorScreenPos();
        bool pressed = ImGui::InvisibleButton("##row", { width, height }, ImGuiButtonFlags_MouseButtonLeft | ImGuiButtonFlags_MouseButtonRight);
        bool hovered = ImGui::IsItemHovered();
        bool held = ImGui::IsItemActive();
        bool rightClick = pressed && ImGui::IsMouseReleased(ImGuiMouseButton_Right);
        bool leftClick = pressed && !rightClick;
        bool showDots = hasPopup(hack) && (!hack.options.empty() || hack.popupExtra || popupOnly);

        ImVec2 end = { p.x + width, p.y + height };
        float dotsLeft = end.x - switchZone - dotsZone;
        if (leftClick) {
            bool inDots = showDots && ImGui::GetIO().MousePos.x >= dotsLeft && ImGui::GetIO().MousePos.x < end.x - switchZone;
            if (inDots || popupOnly) ImGui::OpenPopup("##popup");
            else if (!forbidden) Registry::trigger(hack);
        }
        if (rightClick && hasPopup(hack)) ImGui::OpenPopup("##popup");

        auto dl = ImGui::GetWindowDrawList();
        float rounding = ImGui::GetStyle().FrameRounding;
        ImVec2 inMin = { p.x + 2.f * sc, p.y + 1.f }, inMax = { end.x - 2.f * sc, end.y - 1.f };
        if (hovered) {
            dl->AddRectFilled(inMin, inMax, ImGui::GetColorU32(held ? ImGuiCol_FrameBgActive : ImGuiCol_FrameBgHovered), rounding);
        }

        ImU32 textColor = forbidden ? ImGui::GetColorU32(ImGuiCol_TextDisabled)
            : on || !isToggle ? ImGui::GetColorU32(ImGuiCol_Text) : ImGui::GetColorU32({ 0.66f, 0.68f, 0.72f, 1.f });
        float pad = ImGui::GetStyle().FramePadding.x;
        float textY = p.y + (height - ImGui::GetFontSize()) * 0.5f;
        auto name = displayName(hack);

        // buttons are centred and outlined, toggles left aligned
        float textX = p.x + pad;
        if (hack.type == HackType::Button) {
            float tw = ImGui::CalcTextSize(name.c_str()).x;
            textX = p.x + std::max(pad, (width - tw) * 0.5f);
            dl->AddRect(inMin, inMax, ImGui::GetColorU32(ImGuiCol_Separator), rounding);
        }
        dl->PushClipRect(p, { showDots ? dotsLeft : end.x - switchZone, end.y }, true);
        dl->AddText({ textX, textY }, textColor, name.c_str());

        if (miscOpt("show-binds", true) && canBind(hack)) {
            if (auto bind = keybinds::get(hack.id)) {
                auto label = bind->toString();
                float lw = ImGui::CalcTextSize(label.c_str()).x;
                float right = showDots ? dotsLeft : end.x - switchZone;
                dl->AddText({ right - lw - 4.f * sc, textY }, ImGui::GetColorU32(ImGuiCol_TextDisabled), label.c_str());
            }
        }
        dl->PopClipRect();

        if (hack.isCheat && miscOpt("cheat-markers", true)) {
            dl->AddCircleFilled({ p.x + 4.f * sc, p.y + height * 0.5f }, 2.f * sc, ImGui::GetColorU32(CheatColor));
        }

        if (isToggle) drawSwitch(dl, { end.x - switchZone * 0.5f, p.y + height * 0.5f }, sc, on, forbidden);

        // the options dots only show on hover, to keep the list clean
        if (showDots && (hovered || ImGui::IsPopupOpen("##popup"))) {
            float cx = dotsLeft + dotsZone * 0.5f, cy = p.y + height * 0.5f, gap = 3.5f * sc;
            ImU32 col = ImGui::GetColorU32(ImGuiCol_TextDisabled);
            for (int i = -1; i <= 1; ++i) dl->AddCircleFilled({ cx + i * gap, cy }, 1.2f * sc, col);
        }

        tooltip(hack);
        popup(hack);
    }

    static void valueRow(Hack& hack) {
        std::string name = displayName(hack);
        // '%' in names would break the format string
        std::string escaped;
        for (char c : name) {
            escaped += c;
            if (c == '%') escaped += '%';
        }
        auto format = escaped + " " + hack.format;
        float v = hack.value;
        float sc = theme::scale();
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 2.f * sc);
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 2.f * sc);
        bool forbidden = !safe::allowed(hack);
        // the value is in accent colour when it isn't the default
        bool changed = hack.isOn() && !forbidden;
        if (changed) ImGui::PushStyleColor(ImGuiCol_Text, theme::accent());
        ImGui::BeginDisabled(forbidden);
        if (ImGui::DragFloat("##value", &v, (hack.max - hack.min) / 300.f, hack.min, hack.max, format.c_str(), ImGuiSliderFlags_AlwaysClamp)) {
            Registry::setValue(hack, v);
        }
        ImGui::EndDisabled();
        if (changed) ImGui::PopStyleColor();
        if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) ImGui::OpenPopup("##popup");
        tooltip(hack);
        popup(hack);
    }

    static void customRow(Hack& hack) {
        float sc = theme::scale();
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 2.f * sc);
        ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x - 2.f * sc);
        ImGui::BeginGroup();
        hack.draw();
        ImGui::EndGroup();
        ImGui::PopItemWidth();
        if (ImGui::IsItemHovered() && ImGui::IsMouseReleased(ImGuiMouseButton_Right) && hasPopup(hack)) {
            ImGui::OpenPopup("##popup");
        }
        tooltip(hack);
        popup(hack);
    }

    void hackRow(Hack& hack) {
        ImGui::PushID(hack.id.c_str());
        switch (hack.type) {
            case HackType::Toggle:
            case HackType::Button:
                clickableRow(hack);
                break;
            case HackType::Value:
                valueRow(hack);
                break;
            case HackType::Custom:
                if (hack.draw) customRow(hack);
                else clickableRow(hack);
                break;
        }
        ImGui::PopID();
    }
}
