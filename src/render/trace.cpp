#include "render/trace.h"

Colour Trace::trace(const Ray& ray, const Sphere& sphere, const Light& light) const {
    const std::optional<HitInfo> hitInfo = sphere.hit(ray);
    if (hitInfo) {
        return hitInfo->material->shade(*hitInfo, light);
    }

    return Colour(0.0, 0.0, 0.0);
}
