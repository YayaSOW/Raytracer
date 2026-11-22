#include "render/trace.h"
#include "geometry/hit_info.h"

Colour Trace::trace(const Ray& ray, const Sphere& sphere, const Light& light) const {
    const std::optional<Hit> hit = sphere.hit(ray);
    if (hit) {
        const HitInfo hitInfo{hit->point, hit->normal, hit->material};
        return hit->material->shade(hitInfo, light);
    }

    return Colour(0.0, 0.0, 0.0);
}
