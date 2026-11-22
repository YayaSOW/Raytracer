#ifndef FLAT_SHADER_H
#define FLAT_SHADER_H

#include "material.h"

class FlatShader : public Material {
public:
    using Material::shade;

    explicit FlatShader(const Colour& colour);

    Colour shade(const HitInfo& hitInfo, const Light& light) const override;
};

#endif
