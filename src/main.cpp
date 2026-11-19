#include "camera/camera.h"
#include "colour/colour.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "io/png_saver.h"
#include "ray/ray.h"

int main() {
    constexpr unsigned int width = 800;
    constexpr unsigned int height = 600;
    constexpr double viewHeight = 2.4;
    constexpr double viewWidth = viewHeight * width / height;

    Image image(width, height);
    Camera camera(Vector(0.0, 0.0, -1.0), viewWidth);
    Sphere sphere(Vector(0.0, 0.0, 9.0), 5.0);
    const Colour red(1.0, 0.0, 0.0);

    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            const Ray ray = camera.rayThroughPixel(x, y, width, height);

            if (sphere.hit(ray)) {
                image.setPixel(x, y, red);
            }
        }
    }

    PngSaver saver;
    saver.save(image, "sphere.png");

    return 0;
}
