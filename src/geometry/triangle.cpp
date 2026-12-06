#include "triangle.h"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace {

constexpr double eps = 1e-9;

}

Triangle::Triangle(const Vector& a,
                   const Vector& b,
                   const Vector& c,
                   std::shared_ptr<const Material> material)
    : _a(a), _b(b), _c(c), _material(std::move(material)) {
    if (!_material) {
        throw std::invalid_argument("Triangle material must not be null");
    }
}

std::optional<Hit> Triangle::hit(const Ray& ray) const {
    const Vector e1 = _b - _a;
    const Vector e2 = _c - _a;
    const Vector h = ray.direction().cross(e2);
    const double det = e1.dot(h);
    if (std::abs(det) < eps) {
        return std::nullopt;
    }

    const double inverseDet = 1.0 / det;
    const Vector s = ray.origin() - _a;
    const double u = inverseDet * s.dot(h);
    if (u < -eps || u > 1.0 + eps) {
        return std::nullopt;
    }

    const Vector q = s.cross(e1);
    const double v = inverseDet * ray.direction().dot(q);
    if (v < -eps || u + v > 1.0 + eps) {
        return std::nullopt;
    }

    const double t = inverseDet * e2.dot(q);
    if (t < eps) {
        return std::nullopt;
    }

    Vector normal = e1.cross(e2).normalised();
    if (normal.dot(ray.direction()) > 0.0) {
        normal = normal * -1.0;
    }

    return Hit{t, ray.at(t), normal, _material};
}
