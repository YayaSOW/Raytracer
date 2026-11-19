#include "camera.h"
#include <cmath>
#include <optional>
#include <stdexcept>

Camera::Camera(const Vector& position, double screenWidth)
    : _position(position), _screenWidth(screenWidth) {
    if (!std::isfinite(_screenWidth) || _screenWidth <= 0.0) {
        throw std::invalid_argument("Screen width must be positive and finite");
    }
}

const Vector& Camera::position() const { return _position; }

Vector Camera::direction() const { return Vector(0.0, 0.0, 1.0); }

Ray Camera::rayThroughCenter() const {
    return Ray(_position, direction());
}

Ray Camera::rayThroughPixel(int column, int row, int imageWidth, int imageHeight) const {
    if (imageWidth <= 0 || imageHeight <= 0) {
        throw std::invalid_argument("Image dimensions must be positive");
    }
    if (column < 0 || column >= imageWidth || row < 0 || row >= imageHeight) {
        throw std::out_of_range("Pixel coordinates are outside the image");
    }

    const double pixelSize = _screenWidth / imageWidth;
    const double screenX = (column - imageWidth / 2) * pixelSize;
    const double screenY = (imageHeight / 2 - row) * pixelSize;

    return Ray(_position, Vector(screenX, screenY, direction().z()));
}

void Camera::render(Sphere& sphere, Image& image, const Light& light) {
    for (unsigned int row = 0; row < image.height(); ++row) {
        for (unsigned int column = 0; column < image.width(); ++column) {
            Ray ray = rayThroughPixel(
                static_cast<int>(column),
                static_cast<int>(row),
                static_cast<int>(image.width()),
                static_cast<int>(image.height()));
            image.setPixel(column, row, trace(ray, sphere, light));
        }
    }
}

Colour Camera::trace(Ray& ray, Sphere& sphere, const Light& light) {
    const std::optional<HitInfo> hitInfo = sphere.hit(ray);
    if (hitInfo) {
        return hitInfo->material->shade(*hitInfo, light);
    }

    return Colour(0.0, 0.0, 0.0);
}
