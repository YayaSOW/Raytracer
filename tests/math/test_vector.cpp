#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "math/vector.h"
#include "test_helpers.h"

TEST_CASE("Vectors can be added", "[vector]") {
    const Vector first(1.0, 2.0, 3.0);
    const Vector second(4.0, 5.0, 6.0);

    const Vector result = first + second;

    requireVectorsEqual(result, Vector(5.0, 7.0, 9.0));
}

TEST_CASE("Vectors can be subtracted", "[vector]") {
    const Vector first(-1.0, 4.0, 0.0);
    const Vector second(-5.0, 2.0, 1.0);

    const Vector result = first - second;

    requireVectorsEqual(result, Vector(4.0, 2.0, -1.0));
}

TEST_CASE("Vectors can be multiplied by a scalar", "[vector]") {
    const Vector vector(3.0, 4.0, 0.0);

    const Vector result = 2.0 * vector;

    requireVectorsEqual(result, Vector(6.0, 8.0, 0.0));
}

TEST_CASE("Vectors can be dotted", "[vector]") {
   REQUIRE(Vector(3.0, 4.0, 0.0).dot(Vector(4.0, 3.0, 0.0)) == 24.0);
    REQUIRE(Vector(3.0, 4.0, 0.0).dot(Vector(4.0, -3.0, 0.0)) == 0.0);
    REQUIRE(Vector(3.0, 4.0, 12.0).dot(Vector(4.0, 3.0, 1.0)) == 36.0);
}

TEST_CASE("Vector length is calculated", "[vector]") {
    REQUIRE(Vector(3.0, -4.0, 0.0).length() == 5.0);
    REQUIRE(Vector(3.0, 4.0, 12.0).length() == 13.0);
}

TEST_CASE("Vectors can be normalised", "[vector]") {
    const Vector vector(3.0, -4.0, 0.0);

    const Vector result = vector.normalised();

    //  Vector(0.6, -0.8, 0.0)
    requireVectorsEqual(result, Vector(0.6, -0.8, 0.0));
    REQUIRE(result.length() == Catch::Approx(1.0));
}

TEST_CASE("A (3, 4, 0) vector normalises to (3/5, 4/5, 0)", "[vector]") {
    const Vector result = Vector(3.0, 4.0, 0.0).normalised();

    requireVectorsEqual(result, Vector(3.0 / 5.0, 4.0 / 5.0, 0.0));
}
