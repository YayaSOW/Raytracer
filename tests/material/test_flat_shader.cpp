#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "material/flat_shader.h"

TEST_CASE("FlatShader always returns its configured colour", "[material]") {
    const FlatShader shader(Colour(0.25, 0.5, 0.75));

    const Colour colour = shader.shade();

    REQUIRE(colour.r() == Catch::Approx(0.25));
    REQUIRE(colour.g() == Catch::Approx(0.5));
    REQUIRE(colour.b() == Catch::Approx(0.75));
}
