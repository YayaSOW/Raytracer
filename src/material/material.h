#ifndef MATERIAL_H
#define MATERIAL_H

#include "colour/colour.h"
#include "math/vector.h"

struct HitInfo;
class Light;

class Material {
private:
    Colour _colour;

public:
    explicit Material(const Colour& colour);
    virtual ~Material() = default;

    const Colour& colour() const;

    Colour shade(const Vector& normal, const Vector& toLight) const;
    virtual Colour shade(const HitInfo& hitInfo, const Light& light) const = 0;
};

#endif
