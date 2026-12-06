#include "png_saver.h"
#include "colour_to_byte.h"
#include <lodepng.h>
#include <stdexcept>
#include <vector>

void PngSaver::save(Image& image, const std::string& outputPath) {
    const unsigned int width = image.width();
    const unsigned int height = image.height();
    std::vector<unsigned char> pixels;
    pixels.reserve(static_cast<std::size_t>(width) * height * 3);

    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            const Colour& colour = image.pixel(x, y);
            pixels.push_back(colourComponentToByte(colour.r()));
            pixels.push_back(colourComponentToByte(colour.g()));
            pixels.push_back(colourComponentToByte(colour.b()));
        }
    }

    const unsigned error = lodepng::encode(outputPath, pixels, width, height, LCT_RGB);
    if (error != 0) {
        throw std::runtime_error(
            "Failed to save PNG to '" + outputPath + "': " + lodepng_error_text(error));
    }
}
