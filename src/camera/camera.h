#ifndef CAMERA_H
#define CAMERA_H

#include "colour/colour.h"
#include "image/image.h"
#include "math/vector.h"
#include "ray/ray.h"
#include "scene/scene.h"

class Camera {
private:
    Vector _position;
    double _screenWidth;

public:
    explicit Camera(const Vector& position, double screenWidth = 2.0);

    const Vector& position() const;
    Vector direction() const;
    Ray rayThroughCenter() const;
    Ray rayThroughPixel(int column, int row, int imageWidth, int imageHeight) const;

    Image render(const Scene& scene, int width, int height) const;
};

#endif
