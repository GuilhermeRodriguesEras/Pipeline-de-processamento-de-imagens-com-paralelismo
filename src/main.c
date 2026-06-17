#include <stdio.h>

#include "image.h"
#include "config.h"
#include "filters.h"

int main(int argc, char *argv[])
{
    Config config = config_parse_args(argc, argv);
    PPM_Image *image = ppm_image_load_from_file(config.input_file);

    if (!image)
    {
        fprintf(stderr, "Failed to load image from file: %s\n", config.input_file);
        return 1;
    }

    printf("Image loaded successfully:\n");
    printf("Width: %zu\n", image->width);
    printf("Height: %zu\n", image->height);
    printf("Max Color Value: %zu\n", image->max_color_value);
    printf("Pixel Count: %zu\n", image->pixel_count);

    PPM_Image *blurred_image = filter_blur(image, config);
    if (!blurred_image)
    {
        fprintf(stderr, "Failed to apply blur filter.\n");
        ppm_image_destroy(image);
        return 1;
    }

    ppm_image_save_to_file(blurred_image, "intermediate_blurred.ppm");

    PPM_Image *sharpened_image = filter_sharpen(image, config);
    if (!sharpened_image)
    {
        fprintf(stderr, "Failed to apply sharpen filter.\n");
        ppm_image_destroy(image);
        return 1;
    }

    ppm_image_save_to_file(sharpened_image, "intermediate_sharpened.ppm");

    PPM_Image *grayscale_image = filter_grayscale(sharpened_image, config);
    if (!grayscale_image)
    {
        fprintf(stderr, "Failed to apply grayscale filter.\n");
        ppm_image_destroy(sharpened_image);
        ppm_image_destroy(image);
        return 1;
    }

    if (ppm_image_save_to_file(grayscale_image, config.output_file) != FILE_WRITE_OK)
    {
        fprintf(stderr, "Failed to save image to file: %s\n", config.output_file);
        ppm_image_destroy(grayscale_image);
        ppm_image_destroy(sharpened_image);
        ppm_image_destroy(image);
        return 1;
    }

    printf("Image processed and saved successfully to: %s\n", config.output_file);

    ppm_image_destroy(grayscale_image);
    ppm_image_destroy(sharpened_image);
    ppm_image_destroy(image);
    return 0;
}
