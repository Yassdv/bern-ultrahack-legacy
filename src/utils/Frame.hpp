#pragma once

#include <functional>

namespace bern::frame {
    // Runs `fn` once per frame (after cocos' scheduler), with the real frame time.
    void add(std::function<void(float)> fn);
    // True when the game window has the keyboard focus.
    bool focused();
}
