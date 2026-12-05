// Noclip Limits: Noclip still kills you after N deaths or under an accuracy (logic in Noclip.cpp).
#include <core/Registry.hpp>

using namespace bern;

$execute {
    Registry::toggle("level.noclip-limits", "Noclip Limits", cat::Level)
        .desc("With Noclip on, die anyway below an accuracy or after too many deaths.")
        .toggleOpt("accuracy-on", "Accuracy Limit", true)
        .floatOpt("accuracy", "Accuracy", 90.f, 0.f, 100.f, "%.0f%%")
        .toggleOpt("deaths-on", "Death Limit", false)
        .intOpt("deaths", "Deaths", 5, 1, 1000);
}
