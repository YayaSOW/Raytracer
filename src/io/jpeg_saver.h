#ifndef JPEG_SAVER_H
#define JPEG_SAVER_H

#include "image_saver.h"

class JpegSaver : public ImageSaver {
private:
    int _quality;

public:
    explicit JpegSaver(int quality = 90);

    void save(Image& image, const std::string& outputPath) override;
};

#endif
