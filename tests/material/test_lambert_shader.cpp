#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "geometry/hit_info.h"
#include "light/light.h"
#include "material/lambert_shader.h"

TEST_CASE("LambertShader scales surface colour by light colour and angle", "[material]") {
    const LambertShader shader(Colour(0.8, 0.4, 0.2));
    const HitInfo hitInfo{Vector(0.0, 0.0, 0.0),
                          Vector(0.0, 0.0, 1.0),
                          nullptr};
    const Light light(Vector(0.0, 3.0, 4.0), Colour(0.5, 1.0, 0.25));

    const Colour colour = shader.shade(hitInfo, light);

    REQUIRE(colour.r() == Catch::Approx(0.32));
    REQUIRE(colour.g() == Catch::Approx(0.32));
    REQUIRE(colour.b() == Catch::Approx(0.04));
}

TEST_CASE("LambertShader returns black when the light is behind the surface", "[material]") {
    const LambertShader shader(Colour(0.8, 0.4, 0.2));
    const HitInfo hitInfo{Vector(0.0, 0.0, 0.0),
                          Vector(0.0, 0.0, 1.0),
                          nullptr};
    const Light light(Vector(0.0, 0.0, -2.0), Colour(1.0, 1.0, 1.0));

    const Colour colour = shader.shade(hitInfo, light);

    REQUIRE(colour.r() == Catch::Approx(0.0));
    REQUIRE(colour.g() == Catch::Approx(0.0));
    REQUIRE(colour.b() == Catch::Approx(0.0));
}
