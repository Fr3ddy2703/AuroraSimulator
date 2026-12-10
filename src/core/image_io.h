#pragma once
#ifndef IMAGE_IO_H
#define IMAGE_IO_H

#include "images.h"

/* Image loading and saving to PGM or PPM */

int loadImagePNG(const char* _filename, ImageRGB8* _image);
int loadImageJPEG(const char* _filename, ImageRGB8* _image);

int saveImagePPM(const char* _filename, const ImageRGB8* _image);

int saveLabelPGM(const char* _filename, const LabelMap* _map);

int saveInstancePGM(const char* _filename, const InstanceMap* _iMap);

#endif
