#include <memory>
#include "camera/camera.h"
#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "geometry/triangle.h"
#include "io/jpeg_saver.h"
#include "io/png_saver.h"
#include "material/flat_shader.h"
#include "material/lambert_shader.h"
#include "scene/scene.h"

int main() {
    constexpr unsigned int width = 800;
    constexpr unsigned int height = 600;
    constexpr double screenHeight = 2.4;
    constexpr double screenWidth = screenHeight * width / height;

    const Camera camera(Vector(0.0, 0.0, -1.0), screenWidth);
    Scene scene(Vector(-1.0, 1.0, -1.0));
    scene.add(std::make_unique<Sphere>(
        Vector(0.0, 0.0, 9.0), 5.0,
        std::make_shared<FlatShader>(Colour(1.0, 0.0, 0.0))));
    scene.add(std::make_unique<Plane>(
        Vector(0.0, -5.0, 0.0), Vector(0.0, 1.0, 0.0),
        std::make_shared<FlatShader>(Colour(0.8, 0.8, 0.8))));
    scene.add(std::make_unique<Triangle>(
        Vector(2.5, -1.5, 4.0),
        Vector(5.5, -1.5, 4.0),
        Vector(4.0, 1.5, 4.0),
        std::make_shared<LambertShader>(Colour(0.1, 0.7, 0.2))));

    Image image = camera.render(scene, static_cast<int>(width), static_cast<int>(height));
    PngSaver pngSaver;
    pngSaver.save(image, "image.png");
    JpegSaver jpegSaver;
    jpegSaver.save(image, "image.jpg");

    return 0;
}
