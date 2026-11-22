#include "plane.h"

#include <stdexcept>
#include <utility>

namespace {

Vector normalised(const Vector& vector) {
    if (vector.length() == 0.0) {
        throw std::invalid_argument("Plane normal must not be zero");
    }

    return vector.normalised();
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
    const double denominator = _normal.dot(ray.direction());
    if (denominator == 0.0) {
        return std::nullopt;
    }

    const Vector toPlane = _point - ray.origin();
    const double t = _normal.dot(toPlane) / denominator;
    if (t <= 0.0) {
        return std::nullopt;
    }

    return Hit{t, ray.at(t), _normal, _material};
}
