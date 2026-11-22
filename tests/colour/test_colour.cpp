#include <catch2/catch_test_macros.hpp>
#include "colour/colour.h"
#include "test_helpers.h"

TEST_CASE("Colour stores red, green, and blue values", "[colour]") {
    Colour colour(1.0, 0.5, 0.25);

    requireColoursEqual(colour, Colour(1.0, 0.5, 0.25));
}
