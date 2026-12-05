#pragma once

namespace bern::boot {
    // Call right after Registry::load(). If the previous launch never reached the main menu
    // (freeze or crash at startup), turns off the hacks that touch the window, timing or threads.
    void check();
    // The last launch failed and risky hacks were switched off.
    bool recovering();
}
