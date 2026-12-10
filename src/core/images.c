#include "images.h"
#include <stdint.h>
#include <stdlib.h>

/* Calculates the size of the sample image */

static int calculate_Size(size_t _width, size_t _height, size_t _channels, 
	size_t _bytesPrCh, size_t* _result)
{
	if (_width == 0 || _height == 0)
		return 0;

	if(_width > SIZE_MAX / _height)
		return 0;

	size_t pixel_count = _width * _height;

	if(pixel_count > SIZE_MAX / _channels)
		return 0;

	size_t channel_count = pixel_count * _channels;

	if(channel_count > SIZE_MAX / _bytesPrCh)
		return 0;

	*_result = channel_count * _bytesPrCh;

	return 1;
}

int image_rgbf_create(ImageRGBF* _image, size_t _width, size_t _height)
{
	if(_image == NULL)
		return 0;

	_image->width = 0;
	_image->height = 0;
	_image->pixels = NULL;

	size_t bytes;

	if(!calculate_Size(_width, _height, 3, sizeof(float), &bytes))
		return 0;
	
	_image->pixels = (float*)calloc(1, bytes);

	if (_image->pixels == NULL)
		return 0;
	
	_image->width = _width;
	_image->height = _height;

	return 1;
}

/* Frees memory */

void image_rgbf_free(ImageRGBF* _image)
{
	if(_image == NULL)
		return;
	
	free(_image->pixels);

	_image->pixels = NULL;
	_image->width = 0;
	_image->height = 0;
}

int image_rgb8_create(ImageRGB8* _image, size_t _width, size_t _height)
{
	if(_image == NULL)
		return 0;
	
	_image->width = 0;
	_image->height = 0;
	_image->pixels = NULL;

	size_t bytes;

	if(!calculate_Size(_width, _height, 3, sizeof(uint8_t), &bytes))
		return 0;

	_image->pixels = (uint8_t*)calloc(1, bytes);

	if (_image->pixels == NULL)
		return 0;
	
	_image->width = _width;
	_image->height = _height;

	return 1;
}

void image_rgb8_free(ImageRGB8* _image)
{
	if(_image == NULL)
		return;
	
	free(_image->pixels);

	_image->pixels = NULL;
	_image->width = 0;
	_image->height = 0;
}

int label_map_create(LabelMap* _map, size_t _width, size_t _height)
{
	if(_map == NULL)
		return 0;

	_map->width = 0;
	_map->height = 0;
	_map->pixels = NULL;

	size_t bytes;

	if(!calculate_Size(_width, _height, 1, sizeof(uint16_t), &bytes))
		return 0;

	_map->pixels = (uint16_t*)calloc(1, bytes);

	if(_map->pixels == NULL)
		return 0;

	_map->width = _width;
	_map->height = _height;

	return 1;
}

void label_map_free(LabelMap* _map)
{
	if(_map == NULL)
		return;

	free(_map->pixels);

	_map->pixels = NULL;
	_map->width = 0;
	_map->height = 0;
}

int instance_map_create(InstanceMap* _iMap, size_t _width, size_t _height)
{
	if(_iMap == NULL)
		return 0;
	
	_iMap->width = 0;
	_iMap->height = 0;
	_iMap->pixels = NULL;

	size_t bytes;

	if(!calculate_Size(_width, _height, 1, sizeof(uint16_t), &bytes))
		return 0;
	
	_iMap->pixels = (uint16_t*)calloc(1, bytes);

	if(_iMap->pixels == NULL)
		return 0;
	
		_iMap->width = _width;
		_iMap->height = _height;

		return 1;
}

void instance_map_free(InstanceMap* _iMap)
{
	if(_iMap == NULL)
		return;
	
	free(_iMap->pixels);

	_iMap->pixels = NULL;
	_iMap->width = 0;
	_iMap->height = 0;
}
