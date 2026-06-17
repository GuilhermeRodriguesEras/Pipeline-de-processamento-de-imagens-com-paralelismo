#include <stdio.h>
#include "image.h"
#include "config.h"
#include <stdlib.h>
#include "filtersforpthreads.h"
#include <time.h>

int main(int argc, char *argv[])
{
    Config config = config_parse_args(argc, argv);
    PPM_Image *image = ppm_image_load_from_file(config.input_file);

    if (!image)
    {
        fprintf(stderr, "Failed to load image from file: %s\n", config.input_file);
        return 1;
    }

    int num_threads; 
    if(argc>6) num_threads = atoi(argv[6]);
    else num_threads = 4;

    printf("Using %d threads for processing\n", num_threads);

    PPM_Image *blurred_image = filter_blur_pthreads(image, config, num_threads);
    PPM_Image *sharpened_image = filter_sharpen_pthreads(blurred_image, config, num_threads);
    PPM_Image *grayscale_image = filter_grayscale_pthreads(sharpened_image, config, num_threads);

    if (ppm_image_save_to_file(grayscale_image, config.output_file) != FILE_WRITE_OK)
    {
        fprintf(stderr, "Failed to save output file: %s\n", config.output_file);
    }
    else
    {
        printf("Image saved successfully to %s\n", config.output_file);
    }

    ppm_image_destroy(grayscale_image);
    ppm_image_destroy(sharpened_image);
    ppm_image_destroy(blurred_image);
    ppm_image_destroy(image);

    return 0;
}
