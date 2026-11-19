#ifndef SPHERE_H
#define SPHERE_H

#include "math/vector.h"
#include "material/material.h"
#include "ray/ray.h"
#include <memory>

class Sphere {
private:
    Vector _center;
    double _radius;
    std::shared_ptr<const Material> _material;

public:
    Sphere(const Vector& center, double radius, std::shared_ptr<const Material> material);

    const Vector& center() const;
    double radius() const;
    const Material& material() const;

    // Est ce que ce rayon me touche
    bool hit(const Ray& ray) const;
};

#endif
