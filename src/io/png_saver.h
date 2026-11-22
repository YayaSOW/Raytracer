#ifndef PNG_SAVER_H
#define PNG_SAVER_H

#include "image_saver.h"

class PngSaver : public ImageSaver {
public:
    void save(Image& image, const std::string& outputPath) override;
};

#endif
