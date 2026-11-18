#include "vector.h"
#include <cmath>
#include <stdexcept>

Vector::Vector(double x, double y, double z) : _x(x), _y(y), _z(z) {}

double Vector::x() const { return _x; }

double Vector::y() const { return _y; }

double Vector::z() const { return _z; }

Vector Vector::operator+(const Vector& other) const {
    return {_x + other._x, _y + other._y, _z + other._z};
}

Vector Vector::operator-(const Vector& other) const {
    return {_x - other._x, _y - other._y, _z - other._z};
}

double Vector::dot(const Vector& other) const {
    return _x * other._x + _y * other._y + _z * other._z;
}

double Vector::length() const {
    return std::hypot(_x, _y, _z);
}

Vector Vector::normalised() const {
    const double magnitude = length();
    if (magnitude == 0.0) {
        throw std::domain_error("Cannot normalise a zero-length vector");
    }

    return Vector(_x / magnitude, _y / magnitude, _z / magnitude);
}

Vector operator*(double t, const Vector& v) {
    return Vector(t * v.x(), t * v.y(), t * v.z());
}