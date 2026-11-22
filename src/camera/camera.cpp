#include "camera.h"
#include "render/trace.h"
#include <cmath>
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

Image Camera::render(const Scene& scene, int width, int height) const {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Image dimensions must be positive");
    }

    Image image(static_cast<unsigned int>(width), static_cast<unsigned int>(height));
    const Trace trace;
    for (int row = 0; row < height; ++row) {
        for (int column = 0; column < width; ++column) {
            const Ray ray = rayThroughPixel(column, row, width, height);
            image.setPixel(
                static_cast<unsigned int>(column),
                static_cast<unsigned int>(row),
                trace.trace(ray, scene));
        }
    }

    return image;
}
