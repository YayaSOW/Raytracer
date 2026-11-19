#include "camera/camera.h"
#include "geometry/sphere.h"
#include "image/image.h"
#include "io/png_saver.h"
#include "light/light.h"
#include "material/lambert_shader.h"
#include <memory>

int main() {
    constexpr unsigned int width = 800;
    constexpr unsigned int height = 600;
    constexpr double viewHeight = 2.4;
    constexpr double viewWidth = viewHeight * width / height;

    Image image(width, height);
    Camera camera(Vector(0.0, 0.0, -1.0), viewWidth);
    //jaune
    const auto yellowMaterial = std::make_shared<LambertShader>(Colour(1.0, 1.0, 0.0));
    Sphere sphere(Vector(0.0, 0.0, 9.0), 5.0, yellowMaterial);
    const Light light(Vector(0.0, 0.0, -1.0), Colour(1.0, 1.0, 1.0));
    camera.render(sphere, image, light);

    PngSaver saver;
    saver.save(image, "image.png");

    return 0;
}
