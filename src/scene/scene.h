#ifndef SCENE_H
#define SCENE_H

#include "geometry/hit.h"
#include "geometry/shape.h"
#include "math/vector.h"
#include "ray/ray.h"
#include <memory>
#include <optional>
#include <vector>

class Scene {
private:
    Vector _toLight;
    std::vector<std::unique_ptr<Shape>> _shapes;

public:
    explicit Scene(const Vector& toLight);

    Vector toLight() const;
    void add(std::unique_ptr<Shape> shape);
    std::optional<Hit> nearestHit(const Ray& ray) const;
};

#endif
