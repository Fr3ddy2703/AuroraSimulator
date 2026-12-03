#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "src\core\images.h"
#include "src\core\image_io.h"
#include "src\core\random.h"
#include "src\core\auroraAnalysis.h"
#include "src\core\imageFilters.h"

int main(void)
{
    
    ImageRGB8 image = { 0 };
    LabelMap mask = { 0 };
    LabelMap intensityMask = { 0 };
    LabelMap morphedMask = { 0 };

    // Load the original photograph.
    if (!loadImageJPEG(DATA_DIR
        "samples/ISS067_20220817_192407_aurora_print.jpg",
        &image))
    {
        printf("Failed to load aurora photograph!\n");
        return 1;
    }

    printf("Loaded image: %zu x %zu\n",
        image.width, image.height);


    ImageRGB8 blurredImage = { 0 };

    if (!gaussianBlur(&image, &blurredImage))
    {
        printf("Failed to apply Gaussian blur\n");

        image_rgb8_free(&image);
        return 1;
    }

    // saveImagePPM(DATA_DIR"results/aurora_blurred.ppm", &blurredImage);
    
    if (!intensityThreshold(&image, &intensityMask, 175))
    {   
        printf("Failed to create intensity mask!\n");
        return 1;
    }

    // saveLabelPGM(DATA_DIR "results/aurora_intensity.pgm", &intensityMask);

    // Detect green aurora pixels.
    if (!auroraCreateMask(
        &blurredImage,
        &mask,
        60.0f,   // Minimum hue
        180.0f,  // Maximum hue
        0.15f,   // Minimum saturation
        0.08f))  // Minimum brightness
    {
        printf("Failed to create aurora mask!\n");
        image_rgb8_free(&blurredImage);
        return 1;
    }

    // Save the detection result.
    if (!saveLabelPGM(DATA_DIR
        "results/aurora_mask.pgm",
        &mask))
    {
        printf("Failed to save mask!\n");
    }
    else
    {
        printf("Aurora mask saved successfully!\n");
    }
    
    if(!morphMask(&intensityMask, &morphedMask))
    {
        printf("Failed to open aurora mask\n");
        return 1;
    }

    if(!saveLabelPGM(DATA_DIR"results/aurora_morphed.pgm", &morphedMask))
    {
        printf("Failed to save opened aurora mask\n");
        return 1;
    }
    
    // Release memory.
    label_map_free(&mask);
    label_map_free(&intensityMask);
    label_map_free(&morphedMask);
    image_rgb8_free(&image);

    return 0;
}