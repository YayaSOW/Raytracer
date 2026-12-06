#include <catch2/catch_test_macros.hpp>
#include "io/jpeg_saver.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

class TemporaryDirectory {
private:
    std::filesystem::path _path;

public:
    TemporaryDirectory()
        : _path(std::filesystem::temp_directory_path() /
                ("raytracer-jpeg-test-" + std::to_string(
                    std::chrono::steady_clock::now().time_since_epoch().count()))) {
        std::filesystem::create_directories(_path);
    }

    ~TemporaryDirectory() {
        std::error_code cleanupError;
        std::filesystem::remove_all(_path, cleanupError);
    }

    const std::filesystem::path& path() const { return _path; }
};

Image sampleImage() {
    Image image(2, 1);
    image.setPixel(0, 0, Colour(1.0, 0.0, 0.0));
    image.setPixel(1, 0, Colour(0.0, 1.0, 0.0));
    return image;
}

}

TEST_CASE("save crée le fichier", "[jpeg]") {
    const TemporaryDirectory directory;
    const auto outputPath = directory.path() / "image.jpg";
    Image image = sampleImage();
    JpegSaver saver;

    saver.save(image, outputPath.string());

    REQUIRE(std::filesystem::exists(outputPath));
}

TEST_CASE("le fichier n'est pas vide", "[jpeg]") {
    const TemporaryDirectory directory;
    const auto outputPath = directory.path() / "image.jpg";
    Image image = sampleImage();
    JpegSaver saver;

    saver.save(image, outputPath.string());

    REQUIRE(std::filesystem::exists(outputPath));
    REQUIRE(std::filesystem::file_size(outputPath) > 0);
}

TEST_CASE("le fichier commence par FF D8 et finit par FF D9", "[jpeg]") {
    const TemporaryDirectory directory;
    const auto outputPath = directory.path() / "image.jpg";
    Image image = sampleImage();
    JpegSaver saver;

    saver.save(image, outputPath.string());

    REQUIRE(std::filesystem::exists(outputPath));
    REQUIRE(std::filesystem::file_size(outputPath) >= 4);
    std::ifstream file(outputPath, std::ios::binary);
    unsigned char start[2]{};
    unsigned char end[2]{};
    file.read(reinterpret_cast<char*>(start), 2);
    file.seekg(-2, std::ios::end);
    file.read(reinterpret_cast<char*>(end), 2);

    REQUIRE(file.good());
    REQUIRE(start[0] == 0xFF);
    REQUIRE(start[1] == 0xD8);
    REQUIRE(end[0] == 0xFF);
    REQUIRE(end[1] == 0xD9);
}

TEST_CASE("couleurs hors [0,1] : pas de crash, fichier produit", "[jpeg]") {
    const TemporaryDirectory directory;
    const auto outputPath = directory.path() / "out-of-range.jpg";
    Image image(2, 1);
    image.setPixel(0, 0, Colour(2.0, -0.5, 0.25));
    image.setPixel(1, 0, Colour(-1.0, 1.5, 0.0));
    JpegSaver saver;

    REQUIRE_NOTHROW(saver.save(image, outputPath.string()));
    REQUIRE(std::filesystem::exists(outputPath));
}

TEST_CASE("chemin invalide lève std::runtime_error", "[jpeg]") {
    const TemporaryDirectory directory;
    const auto invalidPath = directory.path() / "missing" / "image.jpg";
    Image image = sampleImage();
    JpegSaver saver;

    REQUIRE_THROWS_AS(saver.save(image, invalidPath.string()), std::runtime_error);
}
