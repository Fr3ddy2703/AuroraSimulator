#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "src\core\images.h"
#include "src\core\image_io.h"
#include "src\core\random.h"
#include "src\core\auroraAnalysis.h"
#include "src\core\imageFilters.h"


// int main(void)
// {

// 	const size_t width = 1024;
// 	const size_t height = 1024;

// 	ImageRGB8 image = { 0 };
// 	LabelMap labels = { 0 };
// 	InstanceMap instances = { 0 };
	
// 	RandomGenerator rng;

// 	randomSeed(&rng, 12345);

// 	if(!image_rgb8_create(&image, width, height))
// 	{
// 		printf("Failed to allocate RGB image \n");
// 		goto cleanup;
// 	}


// 	simualationDefault(&config);

// 	config.seed = 12345;
// 	config.width = 1024;
// 	config.height = 1024;

// 	if (!generateSimulation(&config, &result))
// 	{
// 		printf("Simulation failed. \n");
// 		return 1;
// 	}

// 	saveImagePPM("data/simulated/aurora.ppm", &result.photograph);

// 	saveLabelPGM("data/simulated/labels.pgm", &result.labels);

// 	saveInstancePGM("data/simulated/instances.pgm", &result.instances);

// 	return 0;

// }

// int main(void)
// {
//     const size_t width = 256;
//     const size_t height = 256;

//     ImageRGB8 image = { 0 };
//     LabelMap labels = { 0 };
//     InstanceMap instances = { 0 };

// RandomGenerator rng1 = { 0 };
// RandomGenerator rng2 = { 0 };

// randomSeed(&rng1, 12345);
// randomSeed(&rng2, 12345);

// for (int i = 0; i < 10; i++)
// {
//     float a = randomFloat(&rng1);
//     float b = randomFloat(&rng2);

//     printf("%.9f | %.9f | %s\n",
//         a, b, (a == b) ? "MATCH" : "MISMATCH");
// }
//     int success = 0;

//     // Create the three images.
//     if (!image_rgb8_create(&image, width, height))
//         goto cleanup;

//     if (!label_map_create(&labels, width, height))
//         goto cleanup;

//     if (!instance_map_create(&instances, width, height))
//         goto cleanup;


//     // Fill the RGB image with a dark blue background.
//     for (size_t y = 0; y < height; y++)
//     {
//         for (size_t x = 0; x < width; x++)
//         {
//             size_t index = (y * width + x) * 3;

//             image.pixels[index + 0] = 2;   // Red
//             image.pixels[index + 1] = 5;   // Green
//             image.pixels[index + 2] = 20;  // Blue
//         }
//     }


//     // Add some coloured stars.
//     for (size_t i = 0; i < 100; i++)
//     {
//         size_t x = (i * 37 + 13) % width;
//         size_t y = (i * 71 + 29) % height;

//         size_t index = (y * width + x) * 3;

//         image.pixels[index + 0] = 220;
//         image.pixels[index + 1] = 230;
//         image.pixels[index + 2] = 255;

//         // Label 1 = star.
//         labels.pixels[y * width + x] = 1;

//         // Each star gets a unique instance ID.
//         instances.pixels[y * width + x] = (uint16_t)(i + 1);
//     }


//     // Add a simple rectangular aurora region.
//     for (size_t y = 80; y < 120; y++)
//     {
//         for (size_t x = 30; x < 220; x++)
//         {
//             size_t index = (y * width + x) * 3;
//             size_t mapIndex = y * width + x;

//             image.pixels[index + 0] = 10;
//             image.pixels[index + 1] = 180;
//             image.pixels[index + 2] = 80;

//             // Label 2 = aurora.
//             labels.pixels[mapIndex] = 2;

//             // Instance 101 = this aurora region.
//             instances.pixels[mapIndex] = 101;
//         }
//     }


//     // Save the images.
//     if (!saveImagePPM(DATA_DIR"simulated/test.ppm", &image))
//         goto cleanup;

//     if (!saveLabelPGM(DATA_DIR"simulated/test_labels.pgm", &labels))
//         goto cleanup;

//     if (!saveInstancePGM(DATA_DIR"simulated/test_instances.pgm", &instances))
//         goto cleanup;

//     success = 1;


// cleanup:

//     image_rgb8_free(&image);
//     label_map_free(&labels);
//     instance_map_free(&instances);

//     if (!success)
//     {
//         printf("Image test failed.\n");
//         return 1;
//     }

//     printf("Image test completed successfully!\n");

//     return 0;
// }

// int main(void)
// {
//     ImageRGB8 image = { 0 };

    // if (!loadImageJPEG(DATA_DIR
    //     "samples/ISS067_20220817_192407_aurora_print.jpg",
    //     &image))
//     {
//         printf("Could not load image!\n");
//         return 1;
//     }

//     printf("Image loaded successfully!\n");
//     printf("Width: %zu\n", image.width);
//     printf("Height: %zu\n", image.height);

//     saveImagePPM(DATA_DIR
//         "results/aurora_test.ppm",
//         &image
//     );

//     image_rgb8_free(&image);

//     return 0;
// }


int main(void)
{
    ImageRGB8 image = { 0 };
    LabelMap mask = { 0 };
    LabelMap intensityMask = { 0 };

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

    saveImagePPM(DATA_DIR"results/aurora_blurred.ppm", &blurredImage);
    
    if (!intensityThreshold(&image, &intensityMask, 175))
    {   
        printf("Failed to create intensity mask!\n");
        return 1;
    }

    saveLabelPGM(DATA_DIR "results/aurora_intensity.pgm", &intensityMask);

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

    
    // Release memory.
    label_map_free(&mask);
    label_map_free(&intensityMask);
    image_rgb8_free(&image);

    return 0;
}