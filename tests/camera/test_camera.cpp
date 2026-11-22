#include <catch2/catch_test_macros.hpp>
#include "camera/camera.h"
#include "material/flat_shader.h"
#include "test_helpers.h"
#include <memory>

TEST_CASE("A camera keeps its position and faces positive Z", "[camera]") {
    const Camera camera(Vector(1.0, 2.0, 3.0));
    const Vector direction = camera.direction();

    requireVectorsEqual(camera.position(), Vector(1.0, 2.0, 3.0));
    requireVectorsEqual(direction, Vector(0.0, 0.0, 1.0));
}

TEST_CASE("A camera ray through the center points along positive Z", "[camera]") {
    const Camera camera(Vector(0.0, 0.0, -1.0), 5.0);

    const Ray ray = camera.rayThroughCenter();

    requireVectorsEqual(ray.origin(), Vector(0.0, 0.0, -1.0));
    requireVectorsEqual(ray.direction(), Vector(0.0, 0.0, 1.0));
}

TEST_CASE("Pixel rays use screen coordinates centered on the image", "[camera]") {
    const Camera camera(Vector(0.0, 0.0, 0.0), 5.0);

    const Ray center = camera.rayThroughPixel(2, 1, 5, 3);
    const Ray topRight = camera.rayThroughPixel(4, 0, 5, 3);
    const Ray bottomLeft = camera.rayThroughPixel(0, 2, 5, 3);

    requireVectorsEqual(center.direction(), Vector(0.0, 0.0, 1.0));

    requireVectorsEqual(topRight.direction(), Vector(2.0, 1.0, 1.0));

    requireVectorsEqual(bottomLeft.direction(), Vector(-2.0, -1.0, 1.0));
}

TEST_CASE("Pixel rays scale with screen width and image resolution", "[camera]") {
    const Camera camera(Vector(0.0, 0.0, 0.0), 2.0);

    const Ray ray = camera.rayThroughPixel(384, 64, 512, 256);

    requireVectorsEqual(ray.direction(), Vector(0.5, 0.25, 1.0));
}

TEST_CASE("Camera render fills the image with traced pixel colours", "[camera]") {
    Camera camera(Vector(0.0, 0.0, 0.0), 2.0);
    Sphere sphere(Vector(0.0, 0.0, 3.0), 1.0,
                  std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0)));
    Image image(3, 3);
    const Vector toLight(0.0, 0.0, -1.0);

    camera.render(sphere, image, toLight);

    requireColoursEqual(image.pixel(1, 1), Colour(1.0, 0.0, 0.0));
    requireColoursEqual(image.pixel(0, 0), Colour(0.0, 0.0, 0.0));
}

TEST_CASE("Camera render shades a plus of sphere pixels", "[camera]") {
    Camera camera(Vector(0.0, 0.0, -1.0), 2.5);
    Sphere sphere(Vector(0.0, 0.0, 9.0), 5.0,
                  std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0)));
    Image image(5, 3);
    const Vector toLight(0.0, 0.0, -1.0);

    camera.render(sphere, image, toLight);

    for (unsigned int row = 0; row < image.height(); ++row) {
        for (unsigned int column = 0; column < image.width(); ++column) {
            if (column == 2 && row == 1) {
                requireColoursEqual(image.pixel(column, row), Colour(1.0, 0.0, 0.0));
            } else if ((column == 2 && (row == 0 || row == 2)) ||
                       (row == 1 && (column == 1 || column == 3))) {
                requireColoursEqual(image.pixel(column, row), Colour(0.8, 0.0, 0.0));
            } else {
                requireColoursEqual(image.pixel(column, row), Colour(0.0, 0.0, 0.0));
            }
        }
    }
}
