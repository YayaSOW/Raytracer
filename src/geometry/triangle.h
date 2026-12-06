#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "geometry/hit.h"
#include "geometry/shape.h"
#include "math/vector.h"
#include "material/material.h"
#include "ray/ray.h"
#include <memory>
#include <optional>

class Triangle : public Shape {
private:
    Vector _a;
    Vector _b;
    Vector _c;
    std::shared_ptr<const Material> _material;

public:
    Triangle(const Vector& a,
             const Vector& b,
             const Vector& c,
             std::shared_ptr<const Material> material);

    std::optional<Hit> hit(const Ray& ray) const override;
};

#endif
