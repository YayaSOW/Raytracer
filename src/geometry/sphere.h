#ifndef SPHERE_H
#define SPHERE_H

#include "geometry/hit_info.h"
#include "math/vector.h"
#include "material/material.h"
#include "ray/ray.h"
#include <memory>
#include <optional>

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
    std::optional<HitInfo> hit(const Ray& ray) const;
};

#endif
