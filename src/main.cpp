#include <iostream>
#include "math/vector.h"
#include "ray/ray.h"
#include "geometry/sphere.h"

int main() {
    std::cout << "Hello, Raytracer!\n";

    Vector v1(1.0, 2.0, 3.0);
    Vector v2(4.0, 5.0, 6.0);
    Vector v3 = v1 + v2;
    Ray ray(v1, v2);
    Sphere sphere(Vector(0.0, 0.0, 0.0), 1.0);

    std::cout << "Result: (" << v3.x() << ", " << v3.y() << ", " << v3.z() << ")\n";

    if (sphere.hit(ray)) {
        std::cout << "The ray hits the sphere.\n";
    } else {
        std::cout << "The ray does not hit the sphere.\n";
    }

    return 0;
}
