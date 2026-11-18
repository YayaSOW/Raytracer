#include <catch2/catch_test_macros.hpp>
#include <lodepng.h>
#include "io/png_saver.h"
#include <chrono>
#include <filesystem>
#include <string>
#include <vector>

TEST_CASE("PngSaver writes image pixels to the requested file", "[png]") {
    Image image(2, 1);
    image.setPixel(0, 0, Colour(1.0, 0.0, 0.0));
    image.setPixel(1, 0, Colour(0.5, 1.2, -0.1));

    const auto uniqueId = std::chrono::steady_clock::now().time_since_epoch().count();
    const std::filesystem::path outputPath =
        std::filesystem::temp_directory_path() /
        ("raytracer-png-test-" + std::to_string(uniqueId) + ".png");

    PngSaver saver;
    saver.save(image, outputPath.string());

    std::vector<unsigned char> decodedPixels;
    unsigned int width = 0;
    unsigned int height = 0;
    const unsigned error = lodepng::decode(
        decodedPixels, width, height, outputPath.string(), LCT_RGB, 8);

    std::error_code cleanupError;
    std::filesystem::remove(outputPath, cleanupError);

    REQUIRE_FALSE(cleanupError);
    REQUIRE(error == 0);
    REQUIRE(width == 2);
    REQUIRE(height == 1);
    REQUIRE(decodedPixels.size() == 6);
    REQUIRE(decodedPixels[0] == 255);
    REQUIRE(decodedPixels[1] == 0);
    REQUIRE(decodedPixels[2] == 0);
    REQUIRE(decodedPixels[3] == 128);
    REQUIRE(decodedPixels[4] == 255);
    REQUIRE(decodedPixels[5] == 0);
}
