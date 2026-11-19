#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "camera/camera.h"
#include "material/flat_shader.h"
#include "material/lambert_shader.h"
#include <memory>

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

TEST_CASE("A camera ray through the center points along positive Z", "[camera]") {
    const Camera camera(Vector(0.0, 0.0, -1.0), 5.0);

    const Ray ray = camera.rayThroughCenter();

    REQUIRE(ray.origin().x() == Catch::Approx(0.0));
    REQUIRE(ray.origin().y() == Catch::Approx(0.0));
    REQUIRE(ray.origin().z() == Catch::Approx(-1.0));
    REQUIRE(ray.direction().x() == Catch::Approx(0.0));
    REQUIRE(ray.direction().y() == Catch::Approx(0.0));
    REQUIRE(ray.direction().z() == Catch::Approx(1.0));
}

TEST_CASE("Pixel rays use screen coordinates centered on the image", "[camera]") {
    const Camera camera(Vector(0.0, 0.0, 0.0), 5.0);

    const Ray center = camera.rayThroughPixel(2, 1, 5, 3);
    const Ray topRight = camera.rayThroughPixel(4, 0, 5, 3);
    const Ray bottomLeft = camera.rayThroughPixel(0, 2, 5, 3);

    REQUIRE(center.direction().x() == Catch::Approx(0.0));
    REQUIRE(center.direction().y() == Catch::Approx(0.0));
    REQUIRE(center.direction().z() == Catch::Approx(1.0));

    REQUIRE(topRight.direction().x() == Catch::Approx(2.0));
    REQUIRE(topRight.direction().y() == Catch::Approx(1.0));
    REQUIRE(topRight.direction().z() == Catch::Approx(1.0));

    REQUIRE(bottomLeft.direction().x() == Catch::Approx(-2.0));
    REQUIRE(bottomLeft.direction().y() == Catch::Approx(-1.0));
    REQUIRE(bottomLeft.direction().z() == Catch::Approx(1.0));
}

TEST_CASE("Pixel rays scale with screen width and image resolution", "[camera]") {
    const Camera camera(Vector(0.0, 0.0, 0.0), 2.0);

    const Ray ray = camera.rayThroughPixel(384, 64, 512, 256);

    REQUIRE(ray.direction().x() == Catch::Approx(0.5));
    REQUIRE(ray.direction().y() == Catch::Approx(0.25));
    REQUIRE(ray.direction().z() == Catch::Approx(1.0));
}

TEST_CASE("Camera trace returns the sphere material colour for a hit", "[camera]") {
    Camera camera(Vector(0.0, 0.0, 0.0), 2.0);
    Sphere sphere(Vector(0.0, 0.0, 3.0), 1.0,
                  std::make_shared<FlatShader>(Colour(0.0, 1.0, 0.0)));
    const Light light(Vector(0.0, 0.0, 1.0), Colour(1.0, 1.0, 1.0));
    Ray hitRay(Vector(0.0, 0.0, 0.0), Vector(0.0, 0.0, 1.0));
    Ray missRay(Vector(0.0, 0.0, 0.0), Vector(0.0, 1.0, 1.0));

    const Colour hitColour = camera.trace(hitRay, sphere, light);
    const Colour missColour = camera.trace(missRay, sphere, light);

    REQUIRE(hitColour.r() == Catch::Approx(0.0));
    REQUIRE(hitColour.g() == Catch::Approx(1.0));
    REQUIRE(hitColour.b() == Catch::Approx(0.0));
    REQUIRE(missColour.r() == Catch::Approx(0.0));
    REQUIRE(missColour.g() == Catch::Approx(0.0));
    REQUIRE(missColour.b() == Catch::Approx(0.0));
}

TEST_CASE("Camera render fills the image with traced pixel colours", "[camera]") {
    Camera camera(Vector(0.0, 0.0, 0.0), 2.0);
    Sphere sphere(Vector(0.0, 0.0, 3.0), 1.0,
                  std::make_shared<LambertShader>(Colour(1.0, 0.0, 0.0)));
    Image image(3, 3);
    const Light light(Vector(0.0, 0.0, 0.0), Colour(1.0, 1.0, 1.0));

    camera.render(sphere, image, light);

    REQUIRE(image.pixel(1, 1).r() == Catch::Approx(1.0));
    REQUIRE(image.pixel(1, 1).g() == Catch::Approx(0.0));
    REQUIRE(image.pixel(1, 1).b() == Catch::Approx(0.0));
    REQUIRE(image.pixel(0, 0).r() == Catch::Approx(0.0));
    REQUIRE(image.pixel(0, 0).g() == Catch::Approx(0.0));
    REQUIRE(image.pixel(0, 0).b() == Catch::Approx(0.0));
}
