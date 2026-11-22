#include <catch2/catch_test_macros.hpp>
#include "material/material.h"
#include "test_helpers.h"

class TestMaterial : public Material {
public:
    using Material::shade;

    explicit TestMaterial(const Colour& colour) : Material(colour) {}

    Colour shade(const HitInfo&, const Light&) const override {
        return colour();
    }
};

TEST_CASE("Material stores its colour", "[material]") {
    const TestMaterial material(Colour(1.0, 0.5, 0.0));

    requireColoursEqual(material.colour(), Colour(1.0, 0.5, 0.0));
}

TEST_CASE("Material shades its colour using the non-negative Lambert cosine", "[material]") {
    const TestMaterial material(Colour(1.0, 0.5, 0.0));
    const Vector normal(0.0, 0.0, -1.0);

    requireColoursEqual(
        material.shade(normal, Vector(0.0, 0.0, -1.0)),
        Colour(1.0, 0.5, 0.0));
    requireColoursEqual(
        material.shade(normal, Vector(0.6, 0.0, -0.8)),
        Colour(0.8, 0.4, 0.0));
    requireColoursEqual(
        material.shade(normal, Vector(1.0, 0.0, 0.0)),
        Colour(0.0, 0.0, 0.0));
    requireColoursEqual(
        material.shade(normal, Vector(0.0, 0.0, 1.0)),
        Colour(0.0, 0.0, 0.0));
}
