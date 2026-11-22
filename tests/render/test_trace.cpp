#include <catch2/catch_test_macros.hpp>
#include "geometry/sphere.h"
#include "material/flat_shader.h"
#include "render/trace.h"
#include "test_helpers.h"
#include <memory>

TEST_CASE("Trace shades a central sphere hit with the sun direction", "[trace]") {
    const Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    Scene scene(Vector(0.0, 0.0, -1.0));
    scene.add(std::make_unique<Sphere>(
        Vector(0.0, 0.0, 9.0), 5.0,
        std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0))));
    const Trace tracer;

    const Colour colour = tracer.trace(ray, scene);

    requireColoursEqual(colour, Colour(1.0, 0.0, 0.0));
}

TEST_CASE("Trace shades a sphere hit by the light cosine", "[trace]") {
    const Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    Scene scene(Vector(0.6, 0.0, -0.8));
    scene.add(std::make_unique<Sphere>(
        Vector(0.0, 0.0, 9.0), 5.0,
        std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0))));
    const Trace tracer;

    const Colour colour = tracer.trace(ray, scene);

    requireColoursEqual(colour, Colour(0.8, 0.0, 0.0));
}

TEST_CASE("Trace shades an angled sphere hit with its surface normal", "[trace]") {
    const Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    Scene scene(Vector(0.0, 0.0, -1.0));
    scene.add(std::make_unique<Sphere>(
        Vector(3.0, 0.0, 9.0), 5.0,
        std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0))));
    const Trace tracer;

    const Colour colour = tracer.trace(ray, scene);

    requireColoursEqual(colour, Colour(0.8, 0.0, 0.0));
}

TEST_CASE("Trace gives black when the ray misses the sphere", "[trace]") {
    const Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    Scene scene(Vector(0.0, 0.0, -1.0));
    scene.add(std::make_unique<Sphere>(
        Vector(6.0, 0.0, 9.0), 5.0,
        std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0))));
    const Trace tracer;

    const Colour colour = tracer.trace(ray, scene);

    requireColoursEqual(colour, Colour(0.0, 0.0, 0.0));
}
