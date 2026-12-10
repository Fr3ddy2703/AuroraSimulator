#ifndef AURORA_FEATURES_H
#define AURORA_FEATURES_H

#include "images.h"
#include <stddef.h>
#include <stdint.h>

typedef struct 
{
    /* Detected aurora pixels */
    size_t pixelCount;

    /* Percentage of aurora shown in the image */
    float areaPercentage;

    /* Centre of the region for the detected aurora */
    double centreX;
    double centreY;

    /* Bounding box for the detected aurora region */
    size_t minX;
    size_t minY;
    size_t maxX;
    size_t maxY;

    /* RGB intensity attributes */
    double meanRed;
    double meanGreen;
    double meanBlue;

    uint8_t minGreen;
    uint8_t maxGreen;
    uint8_t peakGreen;

} AuroraFeatures;

int computeAuroraFeatures(const ImageRGB8* _image, const LabelMap* _mask, AuroraFeatures* _features);

#endif