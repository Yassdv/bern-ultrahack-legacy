#pragma once

#include <imgui.h>
#include <string>
#include <vector>

namespace bern::theme {
    struct Preset {
        const char* name;
        ImVec4 accent;
    };

    std::vector<Preset> const& presets();

    // Rebuilds the ImGui style from the theme options and interface scale.
    void apply();
    // Per-frame work (rainbow accent).
    void tick();

    ImVec4 accent();
    float scale(); // effective scale (user scale x screen factor)

    void registerHacks();
    void migrate(); // once, after the settings are loaded
}
