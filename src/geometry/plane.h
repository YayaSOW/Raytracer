#ifndef PLANE_H
#define PLANE_H

#include "geometry/hit.h"
#include "geometry/shape.h"
#include "math/vector.h"
#include "material/material.h"
#include "ray/ray.h"
#include <memory>
#include <optional>

class Plane : public Shape {
private:
    Vector _point;
    Vector _normal;
    std::shared_ptr<const Material> _material;

public:
    Plane(const Vector& point,
          const Vector& normal,
          std::shared_ptr<const Material> material);

    std::optional<Hit> hit(const Ray& ray) const override;
};

#endif
