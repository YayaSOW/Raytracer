#include <catch2/catch_test_macros.hpp>
#include "material/lambert_shader.h"
#include "render/trace.h"
#include "test_helpers.h"
#include <memory>

TEST_CASE("Trace gives the sphere's colour when the ray hits it", "[trace]") {
    const Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    const Sphere sphere(Vector(0.0, 0.0, 9.0), 5.0,
                        std::make_shared<LambertShader>(Colour(1.0, 0.0, 0.0)));
    const Light light(Vector(0.0, 0.0, -1.0), Colour(1.0, 1.0, 1.0));
    const Trace tracer;

    const Colour colour = tracer.trace(ray, sphere, light);

    requireColoursEqual(colour, Colour(1.0, 0.0, 0.0));
}

TEST_CASE("Trace gives black when the ray misses the sphere", "[trace]") {
    const Ray ray(Vector(0.0, 0.0, -1.0), Vector(0.0, 0.0, 1.0));
    const Sphere sphere(Vector(6.0, 0.0, 9.0), 5.0,
                        std::make_shared<LambertShader>(Colour(1.0, 0.0, 0.0)));
    const Light light(Vector(0.0, 0.0, -1.0), Colour(1.0, 1.0, 1.0));
    const Trace tracer;

    const Colour colour = tracer.trace(ray, sphere, light);

    requireColoursEqual(colour, Colour(0.0, 0.0, 0.0));
}
