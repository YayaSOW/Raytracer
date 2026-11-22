#include <catch2/catch_test_macros.hpp>
#include "ray/ray.h"
#include "test_helpers.h"

TEST_CASE("Ray stores origin and direction", "[ray]") {
    Ray ray(Vector(1.0, 2.0, 3.0), Vector(3.0, 4.0, 0.0));

    requireVectorsEqual(ray.origin(), Vector(1.0, 2.0, 3.0));
    requireVectorsEqual(ray.direction(), Vector(3.0, 4.0, 0.0));
}

TEST_CASE("A ray calculates a point at parameter t", "[ray]") {
    const Ray ray(Vector(1.0, 2.0, 3.0), Vector(3.0, 4.0, 0.0));

    const Vector point = ray.at(2.0);

    requireVectorsEqual(point, Vector(7.0, 10.0, 3.0));
}

TEST_CASE("A ray with the client's floor direction calculates points at t", "[ray]") {
    const Ray ray(Vector(0.0, 8.0, 0.0), Vector(3.0, -4.0, 0.0));

    requireVectorsEqual(ray.at(0.0), Vector(0.0, 8.0, 0.0));
    requireVectorsEqual(ray.at(2.0), Vector(6.0, 0.0, 0.0));
}
