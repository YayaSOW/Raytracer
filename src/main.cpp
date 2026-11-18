#include <iostream>
#include "math/vector.h"
#include "ray/ray.h"
#include "geometry/sphere.h"
#include "camera/camera.h"
#include "colour/colour.h"

int main() {
    std::cout << "Hello, Raytracer!\n";

    Vector v1(1.0, 2.0, 3.0);
    Vector v2(4.0, 5.0, 6.0);
    Vector v3 = v1 + v2;
    Ray ray(v1, v2);
    Sphere sphere(Vector(0.0, 0.0, 0.0), 1.0);
    Camera camera(Vector(0, 0, -1));
    Colour colour(0, 0, 0);

    // std::cout << "Result: (" << v3.x() << ", " << v3.y() << ", " << v3.z() << ")\n";

    if (sphere.hit(ray)) {
        Colour colour(1.0, 0.0, 0.0); // Red color for hit
    }
        std::cout << "Colour: (" << colour.r() << ", " << colour.g() << ", " << colour.b() << ")\n";

    return 0;
}
