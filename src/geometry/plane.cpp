#include "plane.h"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace {

double dot(const Vector& first, const Vector& second) {
    return first.x() * second.x() +
           first.y() * second.y() +
           first.z() * second.z();
}

Vector normalised(const Vector& vector) {
    const double length = std::sqrt(dot(vector, vector));
    if (length == 0.0) {
        throw std::invalid_argument("Plane normal must not be zero");
    }

    return Vector(vector.x() / length,
                  vector.y() / length,
                  vector.z() / length);
}

Vector pointAt(const Ray& ray, double t) {
    return Vector(
        ray.origin().x() + t * ray.direction().x(),
        ray.origin().y() + t * ray.direction().y(),
        ray.origin().z() + t * ray.direction().z());
}

}

Plane::Plane(const Vector& point,
             const Vector& normal,
             std::shared_ptr<const Material> material)
    : _point(point), _normal(normalised(normal)), _material(std::move(material)) {
    if (!_material) {
        throw std::invalid_argument("Plane material must not be null");
    }
}

std::optional<Hit> Plane::hit(const Ray& ray) const {
    const double denominator = dot(_normal, ray.direction());
    if (denominator == 0.0) {
        return std::nullopt;
    }

    const Vector toPlane(
        _point.x() - ray.origin().x(),
        _point.y() - ray.origin().y(),
        _point.z() - ray.origin().z());
    const double t = dot(_normal, toPlane) / denominator;
    if (t <= 0.0) {
        return std::nullopt;
    }

    return Hit{t, pointAt(ray, t), _normal, _material};
}
