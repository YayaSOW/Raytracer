#include <catch2/catch_test_macros.hpp>
#include "geometry/hit_info.h"
#include "light/light.h"
#include "material/flat_shader.h"
#include "test_helpers.h"

TEST_CASE("FlatShader always returns its configured colour", "[material]") {
    const FlatShader shader(Colour(0.25, 0.5, 0.75));
    const HitInfo hitInfo{Vector(0.0, 0.0, 0.0),
                          Vector(0.0, 0.0, 1.0),
                          nullptr};
    const Light light(Vector(0.0, 0.0, 1.0), Colour(1.0, 1.0, 1.0));

    const Colour colour = shader.shade(hitInfo, light);

    requireColoursEqual(colour, Colour(0.25, 0.5, 0.75));
}
