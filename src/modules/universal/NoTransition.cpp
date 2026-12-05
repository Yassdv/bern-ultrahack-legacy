// Scene changes happen instantly (registration only, see TransitionCustomiser.cpp).
#include <core/Registry.hpp>

using namespace bern;

$execute {
    Registry::toggle("universal.no-transition", "No Transition", cat::Universal)
        .desc("Removes the black fade between menus.");
}
