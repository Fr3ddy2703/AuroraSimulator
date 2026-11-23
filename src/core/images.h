#pragma once
#ifndef IMAGES_H
#define IMAGES_H

#include <stddef.h>
#include <stdint.h>

typedef struct 
{
	size_t width;
	size_t height;

	float* pixels;
} ImageRGBF;

typedef struct 
{
	size_t width;
	size_t height;

	uint8_t* pixels;
} ImageRGB8;

typedef struct 
{
	size_t width;
	size_t height;

	uint16_t* pixels;
} LabelMap;

typedef struct 
{
	size_t width;
	size_t height;

	uint16_t* pixels;
} InstanceMap;

int image_rgbf_create(ImageRGBF* _image, size_t _width, size_t _height);

void image_rgbf_free(ImageRGBF* _image);

int image_rgb8_create(ImageRGB8* _image, size_t _width, size_t _height);

void image_rgb8_free(ImageRGB8* _image);

int label_map_create(LabelMap* _map, size_t _width, size_t _height);

void label_map_free(LabelMap* _map);

int instance_map_create(InstanceMap* _iMap, size_t _width, size_t _height);

void instance_map_free(InstanceMap* _iMap);

#endif
