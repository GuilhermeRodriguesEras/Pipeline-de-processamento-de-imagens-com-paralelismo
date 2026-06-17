#include <stdio.h>
#include <cuda_runtime.h>

#include "image.h"
#include "config.h"
#include "filtersforcuda.h"

int main(int argc, char *argv[])
{
    Config config = config_parse_args(argc, argv);
    PPM_Image *image = ppm_image_load_from_file(config.input_file);

    if (!image)
    {
        fprintf(stderr, "Failed to load image from file: %s\n", config.input_file);
        return 1;
    }

    printf("Image loaded successfully: %zu x %zu\n", image->width, image->height);

    PPM_Image *blurred_for_sharpen = ppm_image_create(image->width, image->height, image->max_color_value);
    PPM_Image *sharpened_image = ppm_image_create(image->width, image->height, image->max_color_value);
    PPM_Image *grayscale_image = ppm_image_create(image->width, image->height, image->max_color_value);

    if (!blurred_for_sharpen || !sharpened_image || !grayscale_image)
    {
        fprintf(stderr, "Failed to allocate output images.\n");
        ppm_image_destroy(image);
        ppm_image_destroy(blurred_for_sharpen);
        ppm_image_destroy(sharpened_image);
        ppm_image_destroy(grayscale_image);
        return 1;
    }

    cuda_filter_blur(image, blurred_for_sharpen, config.m);
    cuda_filter_sharpen(image, blurred_for_sharpen, sharpened_image, config);
    cuda_filter_grayscale(sharpened_image, grayscale_image);

    if (ppm_image_save_to_file(grayscale_image, config.output_file) != FILE_WRITE_OK)
    {
        fprintf(stderr, "Failed to save image to file: %s\n", config.output_file);
        ppm_image_destroy(grayscale_image);
        ppm_image_destroy(sharpened_image);
        ppm_image_destroy(blurred_for_sharpen);
        ppm_image_destroy(image);
        return 1;
    }

    printf("Image processed and saved successfully to: %s\n", config.output_file);

    ppm_image_destroy(grayscale_image);
    ppm_image_destroy(sharpened_image);
    ppm_image_destroy(blurred_for_sharpen);
    ppm_image_destroy(image);

    return 0;
}