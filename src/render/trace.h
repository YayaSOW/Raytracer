#pragma once

#include "colour/colour.h"
#include "geometry/sphere.h"
#include "light/light.h"
#include "ray/ray.h"

class Trace {
public:
    Colour trace(const Ray& ray, const Sphere& sphere, const Light& light) const;
};
