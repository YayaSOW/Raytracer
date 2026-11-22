#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "math/vector.h"

TEST_CASE("Vectors can be added", "[vector]") {
    const Vector first(1.0, 2.0, 3.0);
    const Vector second(4.0, 5.0, 6.0);

    const Vector result = first + second;

    REQUIRE(result.x() == Catch::Approx(5.0));
    REQUIRE(result.y() == Catch::Approx(7.0));
    REQUIRE(result.z() == Catch::Approx(9.0));
}

TEST_CASE("Vectors can be subtracted", "[vector]") {
    const Vector first(-1.0, 4.0, 0.0);
    const Vector second(-5.0, 2.0, 1.0);

    const Vector result = first - second;

    REQUIRE(result.x() == Catch::Approx(4.0));
    REQUIRE(result.y() == Catch::Approx(2.0));
    REQUIRE(result.z() == Catch::Approx(-1.0));
}

TEST_CASE("Vectors can be dotted", "[vector]") {
    REQUIRE(Vector(3.0, 4.0, 0.0).dot(Vector(4.0, 3.0, 0.0)) == Catch::Approx(24.0));
    REQUIRE(Vector(3.0, 4.0, 0.0).dot(Vector(4.0, -3.0, 0.0)) == Catch::Approx(0.0));
}

TEST_CASE("Vectors can be multiplied by a scalar", "[vector]") {
    const Vector result = 2.0 * Vector(3.0, 4.0, 0.0);

    REQUIRE(result.x() == Catch::Approx(6.0));
    REQUIRE(result.y() == Catch::Approx(8.0));
    REQUIRE(result.z() == Catch::Approx(0.0));
}

TEST_CASE("Vectors can be normalised", "[vector]") {
    const Vector result = Vector(3.0, 4.0, 0.0).normalised();

    REQUIRE(result.x() == Catch::Approx(0.6));
    REQUIRE(result.y() == Catch::Approx(0.8));
    REQUIRE(result.z() == Catch::Approx(0.0));
}
