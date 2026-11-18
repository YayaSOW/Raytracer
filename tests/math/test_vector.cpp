#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>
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

TEST_CASE("Vectors can be multiplied by a scalar", "[vector]") {
    const Vector vector(1.0, 2.0, 3.0);

    const Vector result = 2.0 * vector;

    REQUIRE(result.x() == Catch::Approx(2.0));
    REQUIRE(result.y() == Catch::Approx(4.0));
    REQUIRE(result.z() == Catch::Approx(6.0));
}

TEST_CASE("Vectors can be dotted", "[vector]") {
    const Vector first(1.0, 2.0, 3.0);
    const Vector second(4.0, 5.0, 6.0);

    REQUIRE(first.dot(second) == Catch::Approx(32.0));
}

TEST_CASE("Vector length is calculated", "[vector]") {
    const Vector vector(3.0, 4.0, 0.0);

    REQUIRE(vector.length() == Catch::Approx(5.0));
}

TEST_CASE("Vectors can be normalised", "[vector]") {
    const Vector vector(0.0, 3.0, 4.0);

    const Vector result = vector.normalised();

    REQUIRE(result.x() == Catch::Approx(0.0));
    REQUIRE(result.y() == Catch::Approx(0.6));
    REQUIRE(result.z() == Catch::Approx(0.8));
    REQUIRE(result.length() == Catch::Approx(1.0));
}

TEST_CASE("A zero vector cannot be normalised", "[vector]") {
    const Vector vector(0.0, 0.0, 0.0);

    REQUIRE_THROWS_AS(vector.normalised(), std::domain_error);
}
