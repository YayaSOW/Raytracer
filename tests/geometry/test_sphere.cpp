#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "geometry/sphere.h"
#include "material/flat_shader.h"
#include "ray/ray.h"
#include "test_helpers.h"
#include <memory>
#include <stdexcept>

using Catch::Matchers::WithinAbs;

TEST_CASE("A sphere must have a positive radius", "[sphere]") {
    REQUIRE_THROWS_AS(
        Sphere(Vector(0.0, 0.0, 9.0), 0.0,
               std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0))),
        std::invalid_argument);

    REQUIRE_THROWS_AS(
        Sphere(Vector(0.0, 0.0, 9.0), -1.0,
               std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0))),
        std::invalid_argument);
}

TEST_CASE("Sphere at (0,0,9) radius 5: getters and ray hit", "[sphere]") {
    Sphere sphere(Vector(0.0, 0.0, 9.0), 5.0,
                  std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0)));

    requireVectorsEqual(sphere.center(), Vector(0.0, 0.0, 9.0));
    REQUIRE(sphere.radius() == Catch::Approx(5.0));
    Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    const auto hit = sphere.hit(ray);
    REQUIRE(hit.has_value());
    requireVectorsEqual(hit->point, Vector(0.0, 0.0, 4.0));
    requireVectorsEqual(hit->normal, Vector(0.0, 0.0, -1.0));
}

TEST_CASE("Sphere at (10,0,9) radius 5: getters and ray miss", "[sphere]") {
    Sphere sphere(Vector(10.0, 0.0, 9.0), 5.0,
                  std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0)));

    requireVectorsEqual(sphere.center(), Vector(10.0, 0.0, 9.0));
    REQUIRE(sphere.radius() == Catch::Approx(5.0));

    Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    REQUIRE_FALSE(sphere.hit(ray).has_value());
}

TEST_CASE("Sphere at (0,0,-20) radius 5: getters and ray miss (behind ray)",
          "[sphere]") {
    Sphere sphere(Vector(0.0, 0.0, -20.0), 5.0,
                  std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0)));

    requireVectorsEqual(sphere.center(), Vector(0.0, 0.0, -20.0));
    REQUIRE(sphere.radius() == Catch::Approx(5.0));

    Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    REQUIRE_FALSE(sphere.hit(ray).has_value());
}

TEST_CASE("Sphere at (5,0,9) radius 5: getters and ray hit (edge)", "[sphere]") {
    Sphere sphere(Vector(5.0, 0.0, 9.0), 5.0,
                  std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0)));

    requireVectorsEqual(sphere.center(), Vector(5.0, 0.0, 9.0));
    REQUIRE(sphere.radius() == Catch::Approx(5.0));

    Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    REQUIRE(sphere.hit(ray).has_value());
}

TEST_CASE("A ray with zero direction does not intersect a sphere", "[sphere]") {
    Sphere sphere(Vector(0.0, 0.0, 9.0), 5.0,
                  std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0)));
    Ray ray(Vector(0.0, 0.0, 0.0), Vector(0.0, 0.0, 0.0));

    REQUIRE_FALSE(sphere.hit(ray).has_value());
}

TEST_CASE("A ray through the centre returns the nearest sphere hit", "[sphere]") {
    const Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    const auto material = std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0));
    const Sphere sphere(Vector(0.0, 0.0, 9.0), 5.0, material);

    const auto hit = sphere.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5.0, tolerance));
    requireVectorsEqual(hit->point, Vector(0.0, 0.0, 4.0));
    requireVectorsEqual(hit->normal, Vector(0.0, 0.0, -1.0));
    requireColoursEqual(hit->material->colour(), Colour(1.0, 0.0, 0.0));
}

TEST_CASE("A ray through the side returns a unit outward sphere normal", "[sphere]") {
    const Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    const auto material = std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0));
    const Sphere sphere(Vector(3.0, 0.0, 9.0), 5.0, material);

    const auto hit = sphere.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(6.0, tolerance));
    requireVectorsEqual(hit->point, Vector(0.0, 0.0, 5.0));
    requireVectorsEqual(hit->normal, Vector(-0.6, 0.0, -0.8));
}

TEST_CASE("A ray that misses the sphere has no hit", "[sphere]") {
    const Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    const auto material = std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0));
    const Sphere sphere(Vector(6.0, 0.0, 9.0), 5.0, material);

    REQUIRE_FALSE(sphere.hit(ray).has_value());
}

TEST_CASE("A sphere behind the ray origin has no hit", "[sphere]") {
    const Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    const auto material = std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0));
    const Sphere sphere(Vector(0.0, 0.0, -11.0), 5.0, material);

    REQUIRE_FALSE(sphere.hit(ray).has_value());
}
