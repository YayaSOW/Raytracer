#include "jpeg_saver.h"
#include "colour_to_byte.h"
#include <stb_image_write.h>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

JpegSaver::JpegSaver(int quality) : _quality(quality) {}

void JpegSaver::save(Image& image, const std::string& outputPath) {
    const unsigned int width = image.width();
    const unsigned int height = image.height();
    if (width > static_cast<unsigned int>(std::numeric_limits<int>::max()) ||
        height > static_cast<unsigned int>(std::numeric_limits<int>::max())) {
        throw std::runtime_error(
            "Image dimensions exceed the JPEG encoder's supported range");
    }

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

    const int result = stbi_write_jpg(
        outputPath.c_str(),
        static_cast<int>(width),
        static_cast<int>(height),
        3,
        pixels.data(),
        _quality);
    if (result == 0) {
        throw std::runtime_error("Failed to save JPEG to '" + outputPath + "'");
    }
}
