#pragma once

// Noclip stats for the status overlay (current attempt).
namespace bern::noclip {
    int deaths();     // times the player would have died
    float accuracy(); // % of physics frames spent alive (100 = never touched anything)
    bool touching();  // Noclip saved the player during the last physics frame
}
