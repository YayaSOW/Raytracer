#ifndef MATERIAL_H
#define MATERIAL_H

#include "colour/colour.h"

struct HitInfo;
class Light;

class Material {
public:
    virtual ~Material() = default;

    virtual Colour shade(const HitInfo& hitInfo, const Light& light) const = 0;
};

#endif
