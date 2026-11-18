#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "colour/colour.h"

TEST_CASE("Colour stores red, green, and blue values", "[colour]") {
    Colour colour(1.0, 0.5, 0.25);

    REQUIRE(colour.r() == Catch::Approx(1.0));
    REQUIRE(colour.g() == Catch::Approx(0.5));
    REQUIRE(colour.b() == Catch::Approx(0.25));
}
