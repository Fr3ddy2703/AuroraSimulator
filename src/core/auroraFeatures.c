#include "auroraFeatures.h"
#include <stddef.h>

int computeAuroraFeatures(const ImageRGB8* _image, const LabelMap* _mask, AuroraFeatures* _features)
{
    if(_image == NULL || _mask == NULL || _features == NULL)
        return 0;

    if(_image->pixels == NULL || _mask->pixels == NULL)
        return 0;

    if(_image->width == 0 || _image->height == 0)
        return 0;

    if(_image->width != _mask->width || _image->height != _mask->height)
        return 0;

    *_features = (AuroraFeatures){ 0 };

    _features->minX = _image->width;
    _features->minY = _image->height;
    _features->maxX = 0;
    _features->maxY = 0;
    _features->minGreen = 255;

    double sumX = 0.0;
    double sumY = 0.0;

    double sumRed = 0.0;
    double sumGreen = 0.0;
    double sumBlue = 0.0;

    size_t pixelCount = _image->width * _image->height;

    for (size_t y = 0; y < _image->height; y++)
    {
        for (size_t x = 0; x < _image->width; x++)
        {
            size_t pixelIndex = y * _image->width + x;

            if (_mask->pixels[pixelIndex] == 0)
                continue;

            size_t rgbIndex = pixelIndex * 3;

            uint8_t red = _image->pixels[rgbIndex];
            uint8_t green = _image->pixels[rgbIndex + 1];
            uint8_t blue = _image->pixels[rgbIndex + 2];

            _features->pixelCount++;

            sumX += (double)x;
            sumY += (double)y;

            sumRed += red;
            sumGreen += green;
            sumBlue += blue;

            if(x < _features->minY)
                _features->minX = x;

            if(y < _features->minY)
                _features->minY = y;

            if(x > _features->maxX)
                _features->maxX = x;

            if(y > _features->maxY)
                _features->maxY = y;     
            
            if(green < _features->minGreen)
                _features->minGreen = green;
            
            if(green > _features->maxGreen)
                _features->maxGreen = green;
        }
    }

    if(_features->pixelCount == 0)
        return 1;

    double count = (double)_features->pixelCount;

    _features->centreX = sumX / count;
    _features->centreY = sumY / count;

    _features->meanRed = sumRed / count;
    _features->meanGreen = sumGreen / count;
    _features->meanBlue = sumBlue / count;

    _features->areaPercentage = (float)(100.0 * count / (double)pixelCount);

    _features->peakGreen = _features->maxGreen;

    return 1;

}