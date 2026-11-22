#include "sphere.h"
#include <algorithm>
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

const Colour& Sphere::colour() const { return _material->colour(); }

const Material& Sphere::material() const { return *_material; }

std::optional<HitInfo> Sphere::hit(const Ray& ray) const {
    const Vector offset = ray.origin() - _center;
    const Vector& direction = ray.direction();
    const double a = direction.dot(direction);
    if (a == 0.0) {
        return std::nullopt;
    }

    const double b = 2.0 * direction.dot(offset);
    const double c = offset.dot(offset) - _radius * _radius;
    const double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0) {
        return std::nullopt;
    }

    const double root = std::sqrt(discriminant);
    const double t1 = (-b - root) / (2.0 * a);
    const double t2 = (-b + root) / (2.0 * a);

    const bool t1IsValid = t1 >= 0.0;
    const bool t2IsValid = t2 >= 0.0;
    if (!t1IsValid && !t2IsValid) {
        return std::nullopt;
    }

    const double t = t1IsValid && t2IsValid
                         ? std::min(t1, t2)
                         : (t1IsValid ? t1 : t2);
    const Vector point = ray.at(t);
    const Vector normal = (point - _center).normalised();

    return HitInfo{point, normal, _material};
}
