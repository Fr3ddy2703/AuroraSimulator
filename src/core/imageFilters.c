#include "imageFilters.h"
#include <stddef.h>
#include <stdint.h>

/* Adds Gaussian Blur*/
int gaussianBlur(const ImageRGB8* _source, ImageRGB8* _destination)
{
    if (_source == NULL || _destination == NULL || _source->pixels == NULL 
    || _source->width == 0 || _source->height == 0)
        return 0;

    if (_destination->pixels != NULL)
        return 0;

    if(!image_rgb8_create(_destination, _source->width, _source->height))
        return 0;
    
    const int kernel[3] [3] =
    {
        {1, 2, 1},
        {2, 4, 2},
        {1, 2, 1}
    };

    for (size_t i = 0; i < _source->height; i++)
    {
        for (size_t h = 0; h < _source->width; h++)
        {
            for (size_t j = 0; j < 3; j++)
            {
                int sum = 0;

                for (int k = -1; k <= 1; k++)
                {
                    for (int l = -1; l <= 1; l++)
                    {
                        int ph = (int)h + l;
                        int pi = (int)i + k; 

                        if (ph < 0 || pi < 0 || ph >= (int)_source->width ||
                            pi >= (int)_source->height)
                        continue;
                        
                        size_t index = ((size_t)pi * _source->width + (size_t)ph) * 3 + j;

                        sum += _source->pixels[index] * kernel[k + 1][l + 1];
                    }
                }

                size_t destinationIndex = (i * _destination->width + h) * 3 + j;
                
                _destination->pixels[destinationIndex] = (uint8_t)(sum / 16);
            }
            
        }
        
    }
    
    return 1;
}

/* Erosion for timage filtering */
int erodeMask(const LabelMap*_source, LabelMap* _destination)
{
    if (_source == NULL || _destination == NULL ||
        _source->pixels == NULL || _source->width == 0 || _source->height == 0)
        return 0;

    if(_destination->pixels != NULL || _source == _destination)
        return 0;

    if(!label_map_create(_destination, _source->width, _source->height))
        return 0;

    for (size_t y = 0; y < _source->height; y++)
    {
        for (size_t x = 0; x < _source->width; x++)
        {
            int keepPixel = 1;

            for (int dy = -1; dy <= 1; dy++)
            {
                for(int dx = -1; dx <= 1; dx++)
                {
                    int fx = (int)x + dx;
                    int fy = (int)y + dy;

                    if (fx < 0 || fy < 0 || 
                        fx >= (int)_source->width ||
                        fy >= (int)_source->height)
                    {
                            keepPixel = 0;
                            continue;
                    }
                    
                    size_t index = (size_t) fy * _source->width + (size_t)fx;

                    if (_source->pixels[index] == 0)
                        keepPixel = 0;
                }
            }
            
            
            size_t destinationIndex = y * _destination->width + x;

            if (keepPixel)
            {
                _destination->pixels[destinationIndex] = UINT16_MAX;
            }
            else
            {
                _destination->pixels[destinationIndex] = 0;
            }
            
        }
        
    }
    
    return 1;
}

/* Dilation for image filtering */

int dilationMask(const LabelMap* _source, LabelMap* _destination)
{
    if (_source == NULL || _destination == NULL ||
        _source->pixels == NULL || _source->width == 0 || _source->height == 0)
        return 0;

    if(_destination->pixels != NULL || _source == _destination)
        return 0;
    
    if(!label_map_create(_destination, _source->width, _source->height))
        return 0;
    
    for(size_t y = 0; y < _source->height; y++)
    {
        for (size_t x = 0; x < _source->width; x++)
        {
            int foundWhitePixel = 0;

            for (int ky = -1; ky <= 1; ky++)
            {
                for(int kx = -1; kx <= 1; kx++)
                {
                    int nx = (int)x + kx;
                    int ny = (int)y + ky;

                    if (nx < 0 || ny < 0 || nx >= (int)_source->width || 
                        ny >= (int)_source->height)
                        continue;
                    
                    size_t index = (size_t)ny * _source->width + (size_t)nx;

                    if(_source->pixels[index] != 0)
                    {
                        foundWhitePixel = 1;
                        break;
                    }
                }

                if(foundWhitePixel)
                    break;
            }

            size_t destinationIndex = y * _destination->width + x;

            if(foundWhitePixel)
                _destination->pixels[destinationIndex] = UINT16_MAX;
            else
                _destination->pixels[destinationIndex] = 0;
            
        }
        
    }

    return 1;
    
}


/* Combines the erosion and dilation filters */
int morphMask(const LabelMap* _source, LabelMap* _destination)
{
    if(_source == NULL || _destination == NULL || _source->pixels == NULL ||
        _source->width == 0 || _source->height == 0)
        return 0;

    if(_destination->pixels != NULL || _source == _destination)
        return 0;

    LabelMap erodedMask = { 0 };

    if(!erodeMask(_source, &erodedMask))
        return 0;

    if(!dilationMask(&erodedMask, _destination))
    {
        label_map_free(&erodedMask);
        return 0;
    } 

    label_map_free(&erodedMask);

    return 1;
}

int intensityGrayscale(const ImageRGB8* _source, LabelMap* _mask, uint8_t _threshold)
{
    if(_source == NULL || _mask == NULL || _source->pixels == NULL || 
        _source->width == 0 || _source->height == 0)
        return 0;

    if(_mask->pixels != NULL)
        return 0;
    
    if(_mask->pixels != NULL)
        return 0;

    size_t pixelCount = _source->width * _source->height;

    for (size_t i = 0; i < pixelCount; i++)
    {
        size_t index = i * 3;

        uint8_t green = _source->pixels[index + 1];

        if(green < _threshold)
        {
            _mask->pixels[i] = 0;
        }
        else
        {
            _mask->pixels[i] = (uint16_t)(green * 257u);
        }
    }

    return 1;
}