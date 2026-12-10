#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "src\core\images.h"
#include "src\core\image_io.h"
#include "src\core\auroraAnalysis.h"
#include "src\core\imageFilters.h"
#include "src\core\auroraFeatures.h"

int main(void)
{
    ImageRGB8 image = { 0 };
    ImageRGB8 blurredImage = { 0 };
    LabelMap mask = { 0 };
    LabelMap intensityMask = { 0 };
    LabelMap grayscaleMask = { 0 };
    LabelMap morphedMask = { 0 };
    AuroraFeatures features = { 0 };

    // Load the sample image.
    if (!loadImageJPEG(DATA_DIR
        "samples/ISS067_20220817_192407_aurora_print.jpg",
        &image))
    {
        printf("Failed to load aurora photograph!\n");
        return 1;
    }

    printf("Loaded image: %zu x %zu\n", image.width, image.height);

    if (!gaussianBlur(&image, &blurredImage))
    {
        printf("Failed to apply Gaussian blur\n");

        image_rgb8_free(&image);
        return 1;
    }
    
    if (!intensityThreshold(&image, &intensityMask, 175))
    {   
        printf("Failed to create intensity mask!\n");
        return 1;
    }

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
    
    if(!computeAuroraFeatures(&image, &morphedMask, &features))
    {
        printf("Failed to calculate aurora featrues\n");
        return 1;
    }


    /* Trying to fix the issue */
    printf("\nCreating grayscale mask...\n");

    if (!intensityGrayscale(&image, &grayscaleMask, 175))
    {
     printf("Failed to create grayscale mask!\n");
     return 1;
    }

    printf("Grayscale mask created successfully!\n");

    printf("Saving grayscale mask...\n");

    if (!saveLabelPGM(DATA_DIR "results/aurora_grayscale.pgm", &grayscaleMask))
    {
        printf("Failed to save grayscale mask!\n");
        return 1;
    }

    printf("Grayscale mask saved successfully!\n");

    printf("\n--- Aurora Features ---\n");

    printf("Aurora pixels: %zu\n", features.pixelCount);
    printf("Area coverage: %.2f%%\n", features.areaPercentage);

    printf("Centroid: (%.2f, %.2f)\n",
    features.centreX,
    features.centreY);

    printf("Bounding box: (%zu, %zu) to (%zu, %zu)\n",
    features.minX,
    features.minY,
    features.maxX,
    features.maxY);

    printf("\n--- RGB Statistics ---\n");

    printf("Mean red: %.2f\n", features.meanRed);
    printf("Mean green: %.2f\n", features.meanGreen);
    printf("Mean blue: %.2f\n", features.meanBlue);

    printf("Minimum green: %u\n", (unsigned)features.minGreen);
    printf("Maximum green: %u\n", (unsigned)features.maxGreen);

    if(features.pixelCount == 0)
    {
        printf("No aurora pixels detected \n");
        return 1;
    }

    // Release memory.
    label_map_free(&mask);
    label_map_free(&intensityMask);
    label_map_free(&morphedMask);
    label_map_free(&grayscaleMask);
    image_rgb8_free(&image);
    image_rgb8_free(&blurredImage);

    return 0;
}