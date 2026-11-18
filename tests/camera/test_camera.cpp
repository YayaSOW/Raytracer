#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "camera/camera.h"

TEST_CASE("A camera keeps its position and faces positive Z", "[camera]") {
    const Camera camera(Vector(1.0, 2.0, 3.0));
    const Vector direction = camera.direction();

    REQUIRE(camera.position().x() == Catch::Approx(1.0));
    REQUIRE(camera.position().y() == Catch::Approx(2.0));
    REQUIRE(camera.position().z() == Catch::Approx(3.0));
    REQUIRE(direction.x() == Catch::Approx(0.0));
    REQUIRE(direction.y() == Catch::Approx(0.0));
    REQUIRE(direction.z() == Catch::Approx(1.0));
}
