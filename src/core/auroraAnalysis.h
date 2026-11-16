#ifndef AUROA_ANALYSIS_H
#define AURORA_ANALYSIS_H

#include "images.h"

int auroraCreateMask(const ImageRGB8* _source, LabelMap* _mask, float _minHue, float _minSaturation, float _minValute);

#endif
