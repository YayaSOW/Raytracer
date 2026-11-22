#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "geometry/plane.h"
#include "material/flat_shader.h"
#include "test_helpers.h"
#include <memory>

using Catch::Matchers::WithinAbs;

TEST_CASE("A ray hits the client's floor plane", "[plane]") {
    const Plane floor(Vector(0.0, 0.0, 0.0),
                      Vector(0.0, 1.0, 0.0),
                      std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0)));
    const Ray ray(Vector(0.0, 8.0, 0.0), Vector(3.0, -4.0, 0.0));

    const auto hit = floor.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(2.0, tolerance));
    requireVectorsEqual(hit->point, Vector(6.0, 0.0, 0.0));
    requireVectorsEqual(hit->normal, Vector(0.0, 1.0, 0.0));
    requireColoursEqual(hit->material->colour(), Colour(0.0, 1.0, 0.0));
}

TEST_CASE("A ray hits an angled plane with a normalised normal", "[plane]") {
    const Plane plane(Vector(8.0, 0.0, 0.0),
                      Vector(3.0, 4.0, 0.0),
                      std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0)));
    const Ray ray(Vector(-8.0, 0.0, 0.0), Vector(4.0, 3.0, 0.0));

    const auto hit = plane.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(2.0, tolerance));
    requireVectorsEqual(hit->point, Vector(0.0, 6.0, 0.0));
    requireVectorsEqual(hit->normal, Vector(0.6, 0.8, 0.0));
}

TEST_CASE("A ray parallel to the floor plane does not hit it", "[plane]") {
    const Plane floor(Vector(0.0, 0.0, 0.0),
                      Vector(0.0, 1.0, 0.0),
                      std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0)));
    const Ray ray(Vector(0.0, 8.0, 0.0), Vector(5.0, 0.0, 0.0));

    REQUIRE_FALSE(floor.hit(ray).has_value());
}

TEST_CASE("A plane behind the ray does not register a hit", "[plane]") {
    const Plane floor(Vector(0.0, 0.0, 0.0),
                      Vector(0.0, 1.0, 0.0),
                      std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0)));
    const Ray ray(Vector(0.0, 8.0, 0.0), Vector(3.0, 4.0, 0.0));

    REQUIRE_FALSE(floor.hit(ray).has_value());
}
