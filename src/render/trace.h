#pragma once

#include "colour/colour.h"
#include "scene/scene.h"
#include "ray/ray.h"

class Trace {
public:
    Colour trace(const Ray& ray, const Scene& scene) const;
};
