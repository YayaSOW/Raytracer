#include "render/trace.h"

Colour Trace::trace(const Ray& ray, const Scene& scene) const {
    const std::optional<Hit> hit = scene.nearestHit(ray);
    if (hit) {
        return hit->material->shade(hit->normal, scene.toLight());
    }

    return Colour(0.0, 0.0, 0.0);
}
