#ifndef HIT_INFO_H
#define HIT_INFO_H

#include "material/material.h"
#include "math/vector.h"
#include <memory>

struct HitInfo {
    Vector point;
    Vector normal;
    std::shared_ptr<const Material> material;
};

#endif
