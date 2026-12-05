#include "Theme.hpp"

#include <core/Registry.hpp>
#include <core/I18n.hpp>

#include <Geode/Geode.hpp>
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace bern::theme {
    static HackRef s_theme("menu.theme");
    static HackRef s_scale("menu.scale");
    static float s_hue = 0.f;

    std::vector<Preset> const& presets() {
        static std::vector<Preset> list = {
            { "Bern Teal", { 0.17f, 0.83f, 0.74f, 1.f } },
            { "Glacier", { 0.30f, 0.64f, 1.00f, 1.f } },
            { "Lime", { 0.55f, 0.88f, 0.25f, 1.f } },
            { "Amber", { 1.00f, 0.66f, 0.20f, 1.f } },
            { "Violet", { 0.62f, 0.45f, 1.00f, 1.f } },
            { "Rose", { 0.98f, 0.45f, 0.55f, 1.f } },
            { "Mono", { 0.85f, 0.88f, 0.92f, 1.f } },
        };
        return list;
    }

    static ImVec4 unpack(float rgb) {
        auto v = static_cast<uint32_t>(rgb);
        return { ((v >> 16) & 0xFF) / 255.f, ((v >> 8) & 0xFF) / 255.f, (v & 0xFF) / 255.f, 1.f };
    }

    static float pack(ImVec4 const& c) {
        auto b = [](float f) { return static_cast<uint32_t>(std::clamp(f, 0.f, 1.f) * 255.f + 0.5f); };
        return static_cast<float>((b(c.x) << 16) | (b(c.y) << 8) | b(c.z));
    }

    ImVec4 accent() {
        auto hack = s_theme.get();
        if (!hack) return presets()[0].accent;
        if (hack->optBool("rainbow")) {
            ImVec4 out{ 0, 0, 0, 1 };
            ImGui::ColorConvertHSVtoRGB(s_hue, 0.65f, 0.95f, out.x, out.y, out.z);
            return out;
        }
        return unpack(hack->optNum("accent"));
    }

    float scale() {
        float user = s_scale.get() ? s_scale->value : 1.f;
        float screen = 1.f;
        if (ImGui::GetCurrentContext()) {
            screen = std::max(1.f, ImGui::GetIO().DisplaySize.y / 1080.f);
        }
        return std::clamp(user * screen, 0.3f, 4.f);
    }

    static ImVec4 mix(ImVec4 a, ImVec4 b, float t) {
        return { a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t };
    }

    // Bern look: neutral graphite windows, plain title bars with a small accent mark, accent only where it means
    // something (switches, values, selection).
    static constexpr ImVec4 Slate = { 0.13f, 0.135f, 0.15f, 1.f };

    static void setAccentColors(ImGuiStyle& s, ImVec4 acc) {
        auto dark = mix(acc, { 0, 0, 0, 1 }, 0.35f);
        auto c = s.Colors;
        c[ImGuiCol_Border] = { 1.f, 1.f, 1.f, 0.07f };
        c[ImGuiCol_CheckMark] = acc;
        c[ImGuiCol_SliderGrab] = acc;
        c[ImGuiCol_SliderGrabActive] = dark;
        c[ImGuiCol_ButtonHovered] = mix(acc, Slate, 0.65f);
        c[ImGuiCol_ButtonActive] = mix(acc, Slate, 0.45f);
        c[ImGuiCol_Header] = mix(acc, Slate, 0.75f);
        c[ImGuiCol_HeaderHovered] = mix(acc, Slate, 0.6f);
        c[ImGuiCol_HeaderActive] = mix(acc, Slate, 0.45f);
        c[ImGuiCol_SeparatorActive] = acc;
        c[ImGuiCol_TextSelectedBg] = { acc.x, acc.y, acc.z, 0.35f };
        c[ImGuiCol_NavCursor] = acc;
        c[ImGuiCol_DragDropTarget] = acc;
        c[ImGuiCol_ScrollbarGrabActive] = acc;
    }

    void apply() {
        if (!ImGui::GetCurrentContext()) return;
        auto hack = s_theme.get();
        float bgAlpha = hack ? hack->optNum("opacity") : 0.95f;
        float rounding = hack ? hack->optNum("rounding") : 6.f;

        ImGuiStyle s;
        ImGui::StyleColorsDark(&s);
        s.WindowPadding = { 0.f, 0.f };
        s.FramePadding = { 12.f, 4.5f };
        s.ItemSpacing = { 0.f, 0.f };
        s.ItemInnerSpacing = { 6.f, 4.f };
        s.WindowBorderSize = 1.f;
        s.PopupBorderSize = 1.f;
        s.FrameBorderSize = 0.f;
        s.WindowRounding = rounding;
        s.ChildRounding = rounding;
        s.PopupRounding = rounding;
        s.FrameRounding = rounding * 0.6f;
        s.GrabRounding = rounding * 0.6f;
        s.ScrollbarRounding = rounding;
        s.ScrollbarSize = 6.f;
        s.WindowTitleAlign = { 0.f, 0.5f };
        s.WindowMenuButtonPosition = ImGuiDir_Right;
        s.WindowMinSize = { 32.f, 16.f };

        auto c = s.Colors;
        c[ImGuiCol_Text] = { 0.94f, 0.95f, 0.96f, 1.f };
        c[ImGuiCol_TextDisabled] = { 0.48f, 0.50f, 0.54f, 1.f };
        c[ImGuiCol_WindowBg] = { 0.075f, 0.08f, 0.09f, bgAlpha };
        c[ImGuiCol_PopupBg] = { 0.085f, 0.09f, 0.10f, 0.98f };
        c[ImGuiCol_TitleBg] = { 0.105f, 0.11f, 0.125f, 1.f };
        c[ImGuiCol_TitleBgActive] = { 0.105f, 0.11f, 0.125f, 1.f };
        c[ImGuiCol_TitleBgCollapsed] = { 0.105f, 0.11f, 0.125f, 1.f };
        c[ImGuiCol_FrameBg] = { 0.12f, 0.125f, 0.14f, 1.f };
        c[ImGuiCol_FrameBgHovered] = { 0.155f, 0.16f, 0.18f, 1.f };
        c[ImGuiCol_FrameBgActive] = { 0.19f, 0.195f, 0.22f, 1.f };
        c[ImGuiCol_Button] = Slate;
        c[ImGuiCol_ScrollbarBg] = { 0.f, 0.f, 0.f, 0.f };
        c[ImGuiCol_ScrollbarGrab] = { 0.24f, 0.25f, 0.28f, 1.f };
        c[ImGuiCol_ScrollbarGrabHovered] = { 0.32f, 0.33f, 0.37f, 1.f };
        c[ImGuiCol_Separator] = { 0.17f, 0.175f, 0.195f, 1.f };
        c[ImGuiCol_ResizeGrip] = { 0.f, 0.f, 0.f, 0.f };
        c[ImGuiCol_ResizeGripHovered] = { 0.f, 0.f, 0.f, 0.f };
        c[ImGuiCol_ResizeGripActive] = { 0.f, 0.f, 0.f, 0.f };
        setAccentColors(s, accent());

        float sc = scale();
        s.ScaleAllSizes(sc);
        s.FontSizeBase = 16.f;
        s.FontScaleMain = sc;
        ImGui::GetStyle() = s;
    }

    void tick() {
        auto hack = s_theme.get();
        if (!hack || !hack->optBool("rainbow")) return;
        s_hue = std::fmod(s_hue + ImGui::GetIO().DeltaTime * hack->optNum("rainbow-speed") * 0.1f, 1.f);
        setAccentColors(ImGui::GetStyle(), accent());
    }

    static void drawThemeRow() {
        auto hack = s_theme.get();
        if (!hack) return;
        auto opt = hack->option("preset");
        int current = static_cast<int>(opt->vNum);
        auto const& list = presets();
        auto preview = fmt::format("{}: {}", tr("hack.menu.theme", "Theme"), list[std::clamp(current, 0, (int)list.size() - 1)].name);
        if (ImGui::BeginCombo("##theme", preview.c_str())) {
            for (size_t i = 0; i < list.size(); ++i) {
                ImGui::PushStyleColor(ImGuiCol_Text, list[i].accent);
                if (ImGui::Selectable(list[i].name, static_cast<int>(i) == current)) {
                    opt->vNum = static_cast<float>(i);
                    hack->option("accent")->vNum = pack(list[i].accent);
                    Registry::optionChanged(*hack);
                }
                ImGui::PopStyleColor();
            }
            ImGui::EndCombo();
        }
    }

    // v1.2 and v1.3 changed the default look: older saves get the new one once
    void migrate() {
        auto mod = Mod::get();
        int version = mod->getSavedValue<int>("theme-version", 1);
        if (version >= 3) return;
        mod->setSavedValue("theme-version", 3);
        auto hack = s_theme.get();
        if (!hack) return;
        // v1.2: new colours; v1.3 keeps the colour you picked and only resets the rounding
        std::vector<const char*> keys = { "rounding" };
        if (version < 2) keys = { "preset", "accent", "rounding" };
        for (auto key : keys) {
            if (auto opt = hack->option(key)) opt->vNum = opt->defNum;
        }
        Registry::optionChanged(*hack);
    }

    void registerHacks() {
        Registry::custom("menu.theme", "Theme", cat::Menu, drawThemeRow)
            .desc("Accent colour and look of the menu. Right-click for more options.")
            .comboOpt("preset", "Preset", { "Bern Teal", "Glacier", "Lime", "Amber", "Violet", "Rose", "Mono" }, 0)
            .colorOpt("accent", "Accent colour", 0x2BD4BD)
            .floatOpt("opacity", "Background opacity", 0.95f, 0.3f, 1.f)
            .floatOpt("rounding", "Rounding", 6.f, 0.f, 12.f, "%.0f")
            .toggleOpt("rainbow", "Rainbow accent", false)
            .floatOpt("rainbow-speed", "Rainbow speed", 1.f, 0.1f, 5.f)
            .onChange([](Hack&) { apply(); });

        Registry::value("menu.scale", "Interface Scale", cat::Menu, 1.f, 0.5f, 2.5f, "%.2fx")
            .desc("Size of the whole menu. Automatically bigger on 1440p / 4K screens.")
            .onChange([](Hack&) { apply(); });
    }
}
