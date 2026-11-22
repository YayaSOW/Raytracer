#include <catch2/catch_test_macros.hpp>
#include "geometry/hit_info.h"
#include "light/light.h"
#include "material/lambert_shader.h"
#include "test_helpers.h"

TEST_CASE("LambertShader scales surface colour by light colour and angle", "[material]") {
    const LambertShader shader(Colour(0.8, 0.4, 0.2));
    const HitInfo hitInfo{Vector(0.0, 0.0, 0.0),
                          Vector(0.0, 0.0, 1.0),
                          nullptr};
    const Light light(Vector(0.0, 3.0, 4.0), Colour(0.5, 1.0, 0.25));

    const Colour colour = shader.shade(hitInfo, light);

    requireColoursEqual(colour, Colour(0.32, 0.32, 0.04));
}

TEST_CASE("LambertShader returns black when the light is behind the surface", "[material]") {
    const LambertShader shader(Colour(0.8, 0.4, 0.2));
    const HitInfo hitInfo{Vector(0.0, 0.0, 0.0),
                          Vector(0.0, 0.0, 1.0),
                          nullptr};
    const Light light(Vector(0.0, 0.0, -2.0), Colour(1.0, 1.0, 1.0));

    const Colour colour = shader.shade(hitInfo, light);

    requireColoursEqual(colour, Colour(0.0, 0.0, 0.0));
}

TEST_CASE("LambertShader applies the non-negative light cosine", "[material]") {
    const LambertShader shader(Colour(1.0, 0.5, 0.0));
    const HitInfo hitInfo{Vector(0.0, 0.0, 0.0),
                          Vector(0.0, 0.0, -1.0),
                          nullptr};
    const Colour white(1.0, 1.0, 1.0);

    requireColoursEqual(
        shader.shade(hitInfo, Light(Vector(0.0, 0.0, -1.0), white)),
        Colour(1.0, 0.5, 0.0));
    requireColoursEqual(
        shader.shade(hitInfo, Light(Vector(0.6, 0.0, -0.8), white)),
        Colour(0.8, 0.4, 0.0));
    requireColoursEqual(
        shader.shade(hitInfo, Light(Vector(1.0, 0.0, 0.0), white)),
        Colour(0.0, 0.0, 0.0));
    requireColoursEqual(
        shader.shade(hitInfo, Light(Vector(0.0, 0.0, 1.0), white)),
        Colour(0.0, 0.0, 0.0));
}
