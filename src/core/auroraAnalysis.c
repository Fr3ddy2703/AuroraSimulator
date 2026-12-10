#include "auroraAnalysis.h"

#include <stddef.h>
#include <stdint.h>
#include <math.h>


/* Conversion from RGB to HSV */
static void RGBToHSV(uint8_t _r, uint8_t _g, uint8_t _b, float* _h, float* _s, float* _v)
{
    float r = (float)_r / 255.0f;
    float g = (float)_g / 255.0f;
    float b = (float)_b / 255.0f;

    float maxValue = fmaxf(r, fmaxf(g, b));
    float minValue = fminf(r, fminf(g, b));
    float delta = maxValue - minValue;
    //
    *_v = maxValue;
    *_s = (maxValue == 0.0f)
        ? 0.0f : delta / maxValue;
    
    if (delta == 0.0f)
    {
        *_h = 0.0f;
    }
    else if (maxValue == r)
    {
        *_h = 60.f * fmodf((g - b) / delta, 6.0f);
    }
    else if (maxValue == g)
    {
        *_h = 60.f * (((b - r) / delta) + 2.0f);
    }
    else
    {
        *_h = 60.0f * (((r - g) / delta) + 4.0f);
    }

    if (*_h < 0.0f)
        *_h += 360.0f;
    
}

/* Creating the mask of the aurora */

int auroraCreateMask(const ImageRGB8* _source, LabelMap* _mask, float _minhue, float _maxhue, float _minSaturation, float _minValue)
{
    if (_source == NULL || _mask == NULL || _source->pixels == NULL || _source->width == 0 
        || _source->height == 0)
        return 0;    

    if(_mask->pixels != NULL)
        return 0;

    if(_minhue < 0.0f || _maxhue > 360.f || _minhue > _maxhue || _minSaturation < 0.0f 
        || _minSaturation > 1.0f || _minValue < 0.0f || _minValue > 1.0f)
        return 0;

    if(!label_map_create(_mask, _source->width, _source->height))
        return 0;

    size_t pixelCount = _source->width * _source->height;

    for (size_t i = 0; i < pixelCount; i++)
    {
        size_t index = i * 3;

        float h, s, v;

        RGBToHSV(_source->pixels[index], _source->pixels[index + 1], _source->pixels[index + 2], &h, &s, &v);

        float r = _source->pixels[index];
        float g = _source->pixels[index + 1];
        float b = _source->pixels[index + 2];

        int isGreenAurora =
        h >= 70.0f &&
        h <= 160.0f &&
        s >= 0.20f &&
        v >= 0.12f &&
        g >= r * 1.15f &&
        g >= b * 1.10f;


        _mask->pixels[i] = isGreenAurora ? 65535 : 0;
    }

    return 1;
}

/* Function for setting up the intensity threshold for the aurora mask */

int intensityThreshold(const ImageRGB8* _source, LabelMap* _mask, uint8_t _threshold)
{
    if (_source == NULL || _mask == NULL || _source->pixels == NULL 
        || _source->width == 0 || _source->height == 0)
        return 0;

    if(_mask->pixels != NULL)
        return 0;

    if(!label_map_create(_mask, _source->width, _source->height))
        return 0;

    size_t pixelCount = _source->width * _source->height;

    for (size_t i = 0; i < pixelCount; i++)
    {
        size_t index = i * 3;

        uint8_t green = _source->pixels[index + 1];

        _mask->pixels[i] = green >= _threshold ? 65535 : 0;
    }
    
    return 1;
    
}