#include "lambert_shader.h"
#include "geometry/hit_info.h"
#include "light/light.h"
#include <algorithm>

LambertShader::LambertShader(const Colour& colour) : _colour(colour) {}

Colour LambertShader::shade(const HitInfo& hitInfo, const Light& light) const {
    const Vector directionToLight = (light.position() - hitInfo.point).normalised();
    const double diffuse = std::max(0.0, hitInfo.normal.dot(directionToLight));

    return Colour(
        _colour.r() * light.colour().r() * diffuse,
        _colour.g() * light.colour().g() * diffuse,
        _colour.b() * light.colour().b() * diffuse);
}
