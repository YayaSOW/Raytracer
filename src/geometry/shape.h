#ifndef SHAPE_H
#define SHAPE_H

#include "geometry/hit.h"
#include "ray/ray.h"
#include <optional>

// Every shape returns its nearest hit with t > 0 and a unit normal, or no hit.
class Shape {
public:
    virtual ~Shape() = default;

    virtual std::optional<Hit> hit(const Ray& ray) const = 0;
};

#endif
