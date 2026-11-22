#include "lambert_shader.h"
#include "geometry/hit_info.h"
#include "light/light.h"

LambertShader::LambertShader(const Colour& colour) : Material(colour) {}

Colour LambertShader::shade(const HitInfo& hitInfo, const Light& light) const {
    const Vector directionToLight = (light.position() - hitInfo.point).normalised();
    const Colour diffuse = Material::shade(hitInfo.normal, directionToLight);

    return Colour(
        diffuse.r() * light.colour().r(),
        diffuse.g() * light.colour().g(),
        diffuse.b() * light.colour().b());
}
