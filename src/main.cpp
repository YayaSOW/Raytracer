#include <iostream>
#include "math/vector.h"

int main() {
    std::cout << "Hello, Raytracer!\n";

    Vector v1(1.0, 2.0, 3.0);
    Vector v2(4.0, 5.0, 6.0);
    Vector v3 = v1 + v2;
    Vector v4 = v1 - v2;

    std::cout << "Result: (" << v3.x() << ", " << v3.y() << ", " << v3.z() << ")\n";
    std::cout << "Result: (" << v4.x() << ", " << v4.y() << ", " << v4.z() << ")\n";

    return 0;
}
