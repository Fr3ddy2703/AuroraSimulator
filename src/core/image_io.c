#define STB_IMAGE_IMPLEMENTATION
#include "stb_i\stb_image.h"
#include "image_io.h"
#include <limits.h>
#include <stddef.h>
#include <stdio.h>


static int loadImageSTB(const char* _filename, ImageRGB8* _image)
{
    if(_filename == NULL || _image == NULL)
        return 0;

    if (_image->pixels != NULL)
        return 0;

    int width;
    int height;
    int channels;

    unsigned char* data = stbi_load(_filename, &width, &height, &channels, 3);

    if(data == NULL)
        return 0;
    
    if(width <= 0 || height <= 0)
    {
        stbi_image_free(data);
        return 0;
    }

    size_t w = (size_t)width;
    size_t h = (size_t)height;

    if(w > SIZE_MAX / h || w * h > SIZE_MAX / 3)
    {
        stbi_image_free(data);
        return 0;
    }

    if(!image_rgb8_create(_image, w, h))
    {
        stbi_image_free(data);
        return 0;
    }

    size_t byteCount = w * h * 3;

    memcpy(_image->pixels, data, byteCount);

    stbi_image_free(data);

    return 1;
}

int loadImagePNG(const char* _filename, ImageRGB8* _image)
{
    return loadImageSTB(_filename, _image);
}

int loadImageJPEG(const char* _filename, ImageRGB8* _image)
{
    return loadImageSTB(_filename, _image);
}

static int getPixelCount(size_t _width, size_t _height, size_t* _count)
{
    if(_width == 0 || _height == 0)
        return 0;
    
    if(_width > SIZE_MAX / _height)
        return 0;
    
    *_count = _width * _height;
    return 1;
}

int saveImagePPM(const char* _filename, const ImageRGB8* _image)
{
    if (_image == NULL || _image->pixels == NULL)
     return 0;

    size_t pixelCount;

    if (!getPixelCount(_image->width, _image->height, &pixelCount))
        return 0;
    
    if(pixelCount > SIZE_MAX / 3)
        return 0;

    size_t byteCount = pixelCount * 3;

    FILE* file = fopen(_filename, "wb");

    if(file == NULL)
        return 0;
    
    int success = 1;

    if(fprintf(file, "P6\n%zu %zu\n255\n", _image->width, _image->height) < 0)
        success = 0;
    
    
    if(success && fwrite(_image->pixels, 1, byteCount, file) != byteCount)
        success = 0;
    
    if(fclose(file) != 0)
        success = 0;
    
    return success;
}

int saveLabelPGM(const char* _filename, const LabelMap* _map)
{
    if (_filename == NULL || _map == NULL || _map->pixels == NULL)
        return 0;
   
    FILE* file = fopen(_filename, "wb");

    if(file == NULL)
        return 0;
    
    if(fprintf(file, "P5\n%zu %zu \n65535\n", _map->width, _map->height) < 0)
    {
        fclose(file);
        return 0;
    }

    size_t pixelCount = _map->width * _map->height;

    int success = 1;
    
    for(size_t i = 0; i < pixelCount; i++)
    {
        uint16_t value = _map->pixels[i];

        unsigned char bytes[2];

        bytes[0] = (unsigned char)(value >> 8);
        bytes[1] = (unsigned char)(value & 0xFF);

        if(fwrite(bytes, 1, 2, file) != 2)
        {
        success = 0;
        break;
        }   
    }

    if (fclose(file) != 0)
        success = 0;
    
    return success;
}

int saveInstancePGM(const char* _filename, const InstanceMap* _map)
{
    if(_filename == NULL || _map == NULL || _map->pixels == NULL)
        return 0;
    
    FILE* file = fopen(_filename, "wb");

    if(file == NULL)
        return 0;
    
    if(fprintf(file, "p5\n%zu %zu\n65535\n", _map->width, _map->height) < 0)
    {
        fclose(file);
        return 0;
    }

    size_t pixelCount = _map->width * _map->height;
    int success = 1;

    for(size_t i = 0; i < pixelCount; i++)
    {
        uint16_t value = _map->pixels[i];

        unsigned char bytes[2];

        bytes[0] = (unsigned char)(value >> 8);
        bytes[1] = (unsigned char)(value & 0xFF);

        if(fwrite(bytes, 1, 2, file) != 2)
            success = 0;    
    }

    if(fclose(file) != 0)
        success = 0;
    
    return success;
}