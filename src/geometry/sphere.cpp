#include "sphere.h"
#include "math/vector.h"
#include <cmath>
#include <stdexcept>
#include <utility>

Sphere::Sphere(const Vector& center, double radius, std::shared_ptr<const Material> material)
    : _center(center), _radius(radius), _material(std::move(material)) {
    if (!_material) {
        throw std::invalid_argument("Sphere material must not be null");
    }
}

const Vector& Sphere::center() const { return _center; }

double Sphere::radius() const { return _radius; }

const Material& Sphere::material() const { return *_material; }

bool Sphere::hit(const Ray& ray) const {
    Vector D = ray.direction();
    Vector O = ray.origin();
    Vector C = _center;

    Vector L = O - C;
    double a = D.dot(D);
    double b = 2 * D.dot(L);
    double c = L.dot(L) - _radius * _radius;

    double delta = b * b - 4 * a * c;
    if (delta < 0) {
        return false; // No intersection
    }
    double t1 = (-b - sqrt(delta)) / (2 * a);
    double t2 = (-b + sqrt(delta)) / (2 * a);

    if (t1 >= 0 || t2 >= 0) {
        return true; // Intersection occurs
    }

    return false;
}
