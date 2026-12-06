#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "camera/camera.h"
#include "geometry/plane.h"
#include "geometry/triangle.h"
#include "material/flat_shader.h"
#include "scene/scene.h"
#include "test_helpers.h"
#include <memory>
#include <utility>

using Catch::Matchers::WithinAbs;

namespace {

const Vector vertexA(-1.0, 0.0, 5.0);
const Vector vertexB(1.0, 0.0, 5.0);
const Vector vertexC(0.0, 1.5, 5.0);

std::shared_ptr<FlatShader> triangleMaterial() {
    return std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0));
}

Triangle makeTriangle(std::shared_ptr<const Material> material = triangleMaterial()) {
    return Triangle(vertexA, vertexB, vertexC, std::move(material));
}

}

TEST_CASE("construction sans exception", "[triangle]") {
    REQUIRE_NOTHROW(makeTriangle());
}

TEST_CASE("rayon vers le centroïde touche, t = 5", "[triangle]") {
    const Triangle triangle = makeTriangle();
    const Ray ray(Vector(0.0, 0.0, 0.0), Vector(0.0, 0.1, 1.0));

    const auto hit = triangle.hit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5.0, tolerance));
}

TEST_CASE("le point d'impact est correct", "[triangle]") {
    const Triangle triangle = makeTriangle();
    const Ray ray(Vector(0.0, 0.0, 0.0), Vector(0.0, 0.1, 1.0));

    const auto hit = triangle.hit(ray);

    REQUIRE(hit.has_value());
    requireVectorsEqual(hit->point, Vector(0.0, 0.5, 5.0));
}

TEST_CASE("rayon qui passe à côté renvoie nullopt", "[triangle]") {
    const Triangle triangle = makeTriangle();
    const Ray ray(Vector(0.0, 0.0, 0.0), Vector(2.0, 0.1, 1.0));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("rayon parallèle au plan du triangle renvoie nullopt", "[triangle]") {
    const Triangle triangle = makeTriangle();
    const Ray ray(Vector(0.0, 0.5, 5.0), Vector(1.0, 0.0, 0.0));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("triangle derrière l'origine du rayon renvoie nullopt", "[triangle]") {
    const Triangle triangle(
        Vector(-1.0, 0.0, -5.0),
        Vector(1.0, 0.0, -5.0),
        Vector(0.0, 1.5, -5.0),
        triangleMaterial());
    const Ray ray(Vector(0.0, 0.0, 0.0), Vector(0.0, 0.1, 1.0));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("rayon visant exactement un sommet touche", "[triangle]") {
    const Triangle triangle = makeTriangle();
    const Ray ray(Vector(0.0, 0.0, 0.0), Vector(-0.2, 0.0, 1.0));

    const auto hit = triangle.hit(ray);

    REQUIRE(hit.has_value());
    requireVectorsEqual(hit->point, vertexA);
}

TEST_CASE("la normale est unitaire", "[triangle]") {
    const Triangle triangle = makeTriangle();
    const auto hit = triangle.hit(Ray(
        Vector(0.0, 0.0, 0.0), Vector(0.0, 0.1, 1.0)));

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->normal.length(), WithinAbs(1.0, tolerance));
}

TEST_CASE("la normale est orientée vers le rayon, des deux côtés du triangle",
          "[triangle]") {
    const Triangle triangle = makeTriangle();
    const auto frontHit = triangle.hit(Ray(
        Vector(0.0, 0.0, 0.0), Vector(0.0, 0.1, 1.0)));
    const auto backHit = triangle.hit(Ray(
        Vector(0.0, 0.5, 10.0), Vector(0.0, 0.0, -1.0)));

    REQUIRE(frontHit.has_value());
    REQUIRE(backHit.has_value());
    REQUIRE(frontHit->normal.dot(Vector(0.0, 0.1, 1.0)) < 0.0);
    REQUIRE(backHit->normal.dot(Vector(0.0, 0.0, -1.0)) < 0.0);
}

TEST_CASE("le Hit contient le matériau du triangle", "[triangle]") {
    const auto material = triangleMaterial();
    const Triangle triangle = makeTriangle(material);
    const auto hit = triangle.hit(Ray(
        Vector(0.0, 0.0, 0.0), Vector(0.0, 0.1, 1.0)));

    REQUIRE(hit.has_value());
    REQUIRE(hit->material == material);
}

TEST_CASE("Scene::nearestHit choisit le triangle plutôt qu'un Plane situé derrière",
          "[triangle]") {
    const auto triangleAppearance = triangleMaterial();
    Scene scene(Vector(0.0, 0.0, -1.0));
    scene.add(std::make_unique<Triangle>(
        vertexA, vertexB, vertexC, triangleAppearance));
    scene.add(std::make_unique<Plane>(
        Vector(0.0, 0.0, 8.0), Vector(0.0, 0.0, -1.0),
        std::make_shared<FlatShader>(Colour(0.0, 0.0, 1.0))));
    const Ray ray(Vector(0.0, 0.0, 0.0), Vector(0.0, 0.1, 1.0));

    const auto hit = scene.nearestHit(ray);

    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(5.0, tolerance));
    REQUIRE(hit->material == triangleAppearance);
}

TEST_CASE("Camera::render : pixel central colorié (pas la couleur de fond), pixel de coin = fond",
          "[triangle]") {
    const Camera camera(Vector(0.0, 0.5, 0.0));
    Scene scene(Vector(0.0, 0.0, -1.0));
    scene.add(std::make_unique<Triangle>(
        vertexA, vertexB, vertexC, triangleMaterial()));

    const Image image = camera.render(scene, 3, 3);

    requireColoursEqual(image.pixel(1, 1), Colour(1.0, 0.0, 0.0));
    requireColoursEqual(image.pixel(0, 0), Colour(0.0, 0.0, 0.0));
}
