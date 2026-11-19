#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "light/light.h"

TEST_CASE("Light stores its position and colour", "[light]") {
    const Light light(Vector(1.0, 2.0, 3.0), Colour(0.25, 0.5, 0.75));

    REQUIRE(light.position().x() == Catch::Approx(1.0));
    REQUIRE(light.position().y() == Catch::Approx(2.0));
    REQUIRE(light.position().z() == Catch::Approx(3.0));
    REQUIRE(light.colour().r() == Catch::Approx(0.25));
    REQUIRE(light.colour().g() == Catch::Approx(0.5));
    REQUIRE(light.colour().b() == Catch::Approx(0.75));
}
