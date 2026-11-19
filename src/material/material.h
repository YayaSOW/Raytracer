#ifndef MATERIAL_H
#define MATERIAL_H

#include "colour/colour.h"

class Material {
public:
    virtual ~Material() = default;

    virtual Colour shade() const = 0;
};

#endif
