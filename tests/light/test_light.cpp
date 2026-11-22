#include <catch2/catch_test_macros.hpp>
#include "light/light.h"
#include "test_helpers.h"

TEST_CASE("Light stores its position and colour", "[light]") {
    const Light light(Vector(1.0, 2.0, 3.0), Colour(0.25, 0.5, 0.75));

    requireVectorsEqual(light.position(), Vector(1.0, 2.0, 3.0));
    requireColoursEqual(light.colour(), Colour(0.25, 0.5, 0.75));
}
