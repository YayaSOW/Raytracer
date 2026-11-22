#ifndef LAMBERT_SHADER_H
#define LAMBERT_SHADER_H

#include "material.h"

class LambertShader : public Material {
public:
    using Material::shade;

    explicit LambertShader(const Colour& colour);

    Colour shade(const HitInfo& hitInfo, const Light& light) const override;
};

#endif
