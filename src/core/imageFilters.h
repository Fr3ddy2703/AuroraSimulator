#ifndef IMAGE_FILTERS_H
#define IMAGE_FILTERS_H

#include "images.h"

int gaussianBlur(const ImageRGB8* _source, ImageRGB8* _destination);

int erodeMask(const LabelMap* _source, LabelMap* _destination);

int dilationMask(const LabelMap* _source, LabelMap* _destination);

int morphMask(const LabelMap* _source, LabelMap* _destination);

int intensityGrayscale(const ImageRGB8* _source, LabelMap* _mask, uint8_t _threshold);

#endif