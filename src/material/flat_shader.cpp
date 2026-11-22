#include "flat_shader.h"

FlatShader::FlatShader(const Colour& colour) : Material(colour) {}

Colour FlatShader::shade(const HitInfo&, const Light&) const { return colour(); }
