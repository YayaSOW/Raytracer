#ifndef SPHERE_H
#define SPHERE_H

#include "geometry/hit.h"
#include "geometry/shape.h"
#include "math/vector.h"
#include "material/material.h"
#include "ray/ray.h"
#include <memory>
#include <optional>

class Sphere : public Shape {
private:
    Vector _center;
    double _radius;
    std::shared_ptr<const Material> _material;

public:
    Sphere(const Vector& center, double radius, std::shared_ptr<const Material> material);

    const Vector& center() const;
    double radius() const;
    const Material& material() const;

    std::optional<Hit> hit(const Ray& ray) const override;
};

#endif
