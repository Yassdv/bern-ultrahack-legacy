#pragma once

#include <core/Registry.hpp>
#include <functional>
#include <string>

class PlayLayer;

namespace bern::status {
    // Value of a status line; an empty string hides the line this frame.
    // No provider = the line only shows its format text (custom message).
    using Provider = std::function<std::string(PlayLayer*)>;
    // Colour override for a line this frame (0xRRGGBB), or -1 for the normal colour.
    using ColorProvider = std::function<int()>;

    enum Corner { TopLeft, TopRight, BottomLeft, BottomRight };

    // Registers a status line and its toggle, with "position" and "format" options.
    // `order` sorts lines inside a corner (lower = higher up).
    HackBuilder addItem(std::string id, std::string name, int order, Corner corner,
                        std::string format, Provider provider, ColorProvider color = nullptr);

    // Space kept free at the edge of a corner (the Cheat Indicator sits there).
    void setReserved(Corner corner, float height);

    // 83.5 -> "1:23.500" (or "1:23" without millis)
    std::string formatTime(double seconds, bool millis = true);
}
