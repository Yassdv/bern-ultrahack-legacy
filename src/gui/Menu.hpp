#pragma once

#include <core/Hack.hpp>
#include <string>
#include <string_view>

namespace bern::gui {
    void init(); // sets up ImGui; call once the mod is loaded
    void toggle();
    bool isOpen();

    void sortWindows();     // "Sort Interface": stack windows in columns
    void requestSort();     // sort on one of the next frames (safe before ImGui exists)
    void showKeybindList(); // floating list of every keybind
    void saveLayout();

    // Favourites window
    bool isFavourite(std::string const& id);
    void setFavourite(std::string const& id, bool favourite);

    std::string& searchQuery();
    bool consumeFocusSearch();

    // Widgets.cpp
    void hackRow(Hack& hack);
    bool matchesSearch(Hack const& hack, std::string_view query);
    std::string displayName(Hack const& hack);
}
