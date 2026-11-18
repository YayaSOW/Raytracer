#ifndef IMAGE_SAVER_H
#define IMAGE_SAVER_H

#include "image/image.h"
#include <string>

class ImageSaver {
public:
    virtual ~ImageSaver() = default;

    virtual void save(Image& image, const std::string& outputPath) = 0;
};

#endif
