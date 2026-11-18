#ifndef CAMERA_H
#define CAMERA_H

#include "math/vector.h"

class Camera {
private:
    Vector _position;

public:
    explicit Camera(const Vector& position);

    const Vector& position() const;
    Vector direction() const;
};

#endif
