#include "camera/camera.h"
#include "colour/colour.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "io/png_saver.h"
#include "ray/ray.h"
#include <iostream>

int main() {
    std::cout << "Hello, Raytracer!\n";

    Camera camera(Vector(0, 0, -1));
    Ray ray = camera.rayThroughCenter();

    // Sphere, centre et rayon
    Sphere sphere(Vector(0, 0, 9), 5);


    Colour colour(0, 0, 0);
    bool hit = sphere.hit(ray);
    if (hit) {
       colour = Colour(1, 0, 0);
    }

    std::cout << "Colour: (" << colour.r() << ", " << colour.g() << ", " << colour.b() << ")\n"; 


    Image image(256, 256);
    image.setPixel(128, 128, colour);

    PngSaver saver = PngSaver();
    saver.save(image, "output.png");

    return 0;
}
