#ifndef LIGHT_H
#define LIGHT_H

#include "colour/colour.h"
#include "math/vector.h"

class Light {
private:
    Vector _position;
    Colour _colour;

public:
    Light(const Vector& position, const Colour& colour);

    const Vector& position() const;
    const Colour& colour() const;
};

#endif
