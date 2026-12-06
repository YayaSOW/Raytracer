#ifndef VECTOR_H
#define VECTOR_H

class Vector {
private:
    double _x;
    double _y;
    double _z;

public:
    Vector(double x, double y, double z);

    double x() const;
    double y() const;
    double z() const;
    double length() const;
    Vector normalised() const;

    Vector operator+(const Vector& other) const;
    Vector operator-(const Vector& other) const;
    double dot(const Vector& other) const;
    Vector cross(const Vector& other) const;
    Vector operator*(double scalar) const;
};

Vector operator*(double scalar, const Vector& vector);

#endif
