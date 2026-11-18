#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include "image/image.h"

TEST_CASE("setPixel stores a colour at its column and row", "[image]") {
    Image image(4, 3);
    const Colour colour(1.0, 0.5, 0.25);

    image.setPixel(3, 2, colour);

    REQUIRE(image.width() == 4);
    REQUIRE(image.height() == 3);

    for (unsigned int y = 0; y < image.height(); ++y) {
        for (unsigned int x = 0; x < image.width(); ++x) {
            const Colour& pixel = image.pixel(x, y);

            if (x == 3 && y == 2) {
                REQUIRE(pixel.r() == Catch::Approx(1.0));
                REQUIRE(pixel.g() == Catch::Approx(0.5));
                REQUIRE(pixel.b() == Catch::Approx(0.25));
            } else {
                REQUIRE(pixel.r() == Catch::Approx(0.0));
                REQUIRE(pixel.g() == Catch::Approx(0.0));
                REQUIRE(pixel.b() == Catch::Approx(0.0));
            }
        }
    }
}
