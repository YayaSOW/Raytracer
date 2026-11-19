#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "geometry/sphere.h"
#include "material/flat_shader.h"
#include "ray/ray.h"
#include <memory>

TEST_CASE("Sphere at (0,0,9) radius 5: getters and ray hit", "[sphere]") {
    Sphere sphere(Vector(0.0, 0.0, 9.0), 5.0,
                  std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0)));

    REQUIRE(sphere.center().x() == Catch::Approx(0.0));
    REQUIRE(sphere.center().y() == Catch::Approx(0.0));
    REQUIRE(sphere.center().z() == Catch::Approx(9.0));
    REQUIRE(sphere.radius() == Catch::Approx(5.0));

    Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    REQUIRE(sphere.hit(ray) == true);
}

TEST_CASE("Sphere at (10,0,9) radius 5: getters and ray miss", "[sphere]") {
    Sphere sphere(Vector(10.0, 0.0, 9.0), 5.0,
                  std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0)));

    REQUIRE(sphere.center().x() == Catch::Approx(10.0));
    REQUIRE(sphere.center().y() == Catch::Approx(0.0));
    REQUIRE(sphere.center().z() == Catch::Approx(9.0));
    REQUIRE(sphere.radius() == Catch::Approx(5.0));

    Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    REQUIRE(sphere.hit(ray) == false);
}

TEST_CASE("Sphere at (0,0,-20) radius 5: getters and ray miss (behind ray)",
          "[sphere]") {
    Sphere sphere(Vector(0.0, 0.0, -20.0), 5.0,
                  std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0)));

    REQUIRE(sphere.center().x() == Catch::Approx(0.0));
    REQUIRE(sphere.center().y() == Catch::Approx(0.0));
    REQUIRE(sphere.center().z() == Catch::Approx(-20.0));
    REQUIRE(sphere.radius() == Catch::Approx(5.0));

    Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    REQUIRE(sphere.hit(ray) == false);
}

TEST_CASE("Sphere at (5,0,9) radius 5: getters and ray hit (edge)", "[sphere]") {
    Sphere sphere(Vector(5.0, 0.0, 9.0), 5.0,
                  std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0)));

    REQUIRE(sphere.center().x() == Catch::Approx(5.0));
    REQUIRE(sphere.center().y() == Catch::Approx(0.0));
    REQUIRE(sphere.center().z() == Catch::Approx(9.0));
    REQUIRE(sphere.radius() == Catch::Approx(5.0));

    Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    REQUIRE(sphere.hit(ray) == true);
}
