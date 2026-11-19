#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "ray/ray.h"

TEST_CASE("Ray stores origin and direction", "[ray]") {
    Ray ray(Vector(1.0, 2.0, 3.0), Vector(3.0, 4.0, 0.0));

    REQUIRE(ray.origin().x() == Catch::Approx(1.0));
    REQUIRE(ray.origin().y() == Catch::Approx(2.0));
    REQUIRE(ray.origin().z() == Catch::Approx(3.0));
    REQUIRE(ray.direction().x() == Catch::Approx(3.0));
    REQUIRE(ray.direction().y() == Catch::Approx(4.0));
    REQUIRE(ray.direction().z() == Catch::Approx(0.0));
}

TEST_CASE("A ray calculates a point at parameter t", "[ray]") {
    const Ray ray(Vector(1.0, 2.0, 3.0), Vector(3.0, 4.0, 0.0));

    const Vector point = ray.at(2.0);

    REQUIRE(point.x() == Catch::Approx(7.0));
    REQUIRE(point.y() == Catch::Approx(10.0));
    REQUIRE(point.z() == Catch::Approx(3.0));
}
