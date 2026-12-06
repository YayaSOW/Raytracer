#ifndef COLOUR_TO_BYTE_H
#define COLOUR_TO_BYTE_H

#include <algorithm>
#include <cmath>
#include <stdexcept>

inline unsigned char colourComponentToByte(double component) {
    if (!std::isfinite(component)) {
        throw std::invalid_argument("Colour components must be finite");
    }

    return static_cast<unsigned char>(
        std::clamp(component, 0.0, 1.0) * 255.0 + 0.5);
}

#endif
