#include "ray.h"

Ray::Ray(const Vector& origin, const Vector& direction)
    : _origin(origin), _direction(direction) {}

const Vector& Ray::origin() const { return _origin; }

const Vector& Ray::direction() const { return _direction; }

Vector Ray::at(double t) const {
    return Vector(
        _origin.x() + t * _direction.x(),
        _origin.y() + t * _direction.y(),
        _origin.z() + t * _direction.z());
}
