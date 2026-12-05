#pragma once

#include <Geode/utils/Keyboard.hpp>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace bern::keybinds {
    // Special id for the key that opens the menu.
    inline constexpr const char* MenuId = "__menu";

    void init();

    std::optional<geode::Keybind> get(std::string const& id);
    void set(std::string const& id, geode::Keybind bind);
    void clear(std::string const& id);
    void clearAll(); // keeps the menu key
    std::vector<std::pair<std::string, geode::Keybind>> list();

    // Next key press is assigned to `id`.
    void beginCapture(std::string id);
    void cancelCapture();
    bool capturing();
    std::string const& captureTarget();

    void setMenuCallback(std::function<void()> cb);
    std::string label(std::string const& id); // "Ctrl + K" or "None"
}
