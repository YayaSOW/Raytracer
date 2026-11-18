#include "png_saver.h"
#include <lodepng.h>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {

unsigned char toByte(double component) {
    if (!std::isfinite(component)) {
        throw std::invalid_argument("Colour components must be finite");
    }

    return static_cast<unsigned char>(
        std::lround(std::clamp(component, 0.0, 1.0) * 255.0));
}

}

void PngSaver::save(Image& image, const std::string& outputPath) {
    const unsigned int width = image.width();
    const unsigned int height = image.height();
    std::vector<unsigned char> pixels;
    pixels.reserve(static_cast<std::size_t>(width) * height * 3);

    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            const Colour& colour = image.pixel(x, y);
            pixels.push_back(toByte(colour.r()));
            pixels.push_back(toByte(colour.g()));
            pixels.push_back(toByte(colour.b()));
        }
    }

    const unsigned error = lodepng::encode(outputPath, pixels, width, height, LCT_RGB);
    if (error != 0) {
        throw std::runtime_error(
            "Failed to save PNG to '" + outputPath + "': " + lodepng_error_text(error));
    }
}
