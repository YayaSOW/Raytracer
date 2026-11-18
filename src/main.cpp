#include "camera/camera.h"
#include "colour/colour.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "io/png_saver.h"
#include "ray/ray.h"
#include <iostream>

int main() {
    constexpr unsigned int width = 800;
    constexpr unsigned int height = 600;
    constexpr double viewHeight = 2.4;
    constexpr double viewWidth = viewHeight * width / height;

    Image image(width, height);
    Camera camera(Vector(0.0, 0.0, -1.0));
    Sphere sphere(Vector(0.0, 0.0, 9.0), 5.0);
    const Colour red(1.0, 0.0, 0.0);
    const double forwardDirection = camera.direction().z();

    // Les pixels sont convertis en points du plan de vue, en inversant Y pour
    // faire correspondre la première ligne de l'image au haut de la scène.
    for (unsigned int y = 0; y < height; ++y) {
        for (unsigned int x = 0; x < width; ++x) {
            const double viewX =
                ((x + 0.5) / width - 0.5) * viewWidth;
            const double viewY =
                (0.5 - (y + 0.5) / height) * viewHeight;
            const Ray ray(camera.position(),
                          Vector(viewX, viewY, forwardDirection));

            if (sphere.hit(ray)) {
                image.setPixel(x, y, red);
            }
        }
    }

    PngSaver saver;
    saver.save(image, "sphere.png");

    return 0;
}
