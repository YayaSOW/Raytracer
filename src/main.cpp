#include "camera/camera.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "io/png_saver.h"

int main() {
    constexpr unsigned int width = 800;
    constexpr unsigned int height = 600;
    constexpr double viewHeight = 2.4;
    constexpr double viewWidth = viewHeight * width / height;

    Image image(width, height);
    Camera camera(Vector(0.0, 0.0, -1.0), viewWidth);
    Sphere sphere(Vector(0.0, 0.0, 9.0), 5.0);
    camera.render(sphere, image);

    PngSaver saver;
    saver.save(image, "sphere.png");

    return 0;
}
