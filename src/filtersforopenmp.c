#include "filters.h"
#include <math.h>
#include <stdio.h>
#include <omp.h>

PPM_Image *filter_blur_parallel(PPM_Image *image, Config config)
{
    PPM_Image *blurred_image = ppm_image_create(image->width, image->height, image->max_color_value);
    if (!blurred_image)
    {
        return NULL;
    }

    #pragma omp parallel for collapse(2) schedule(dynamic)
    for (size_t y = 0; y < image->height; ++y)
    {
        for (size_t x = 0; x < image->width; ++x)
        {
            size_t index = (y * image->width + x) * COLOR_CHANNELS;
            unsigned char r = image->data[index];
            unsigned char g = image->data[index + 1];
            unsigned char b = image->data[index + 2];

            size_t radius = get_varible_radius(r, g, b, config.m);

            blurred_image->data[index]     = blur_single_pixel(image, x, y, 0, radius);
            blurred_image->data[index + 1] = blur_single_pixel(image, x, y, 1, radius);
            blurred_image->data[index + 2] = blur_single_pixel(image, x, y, 2, radius);
        }
    }

    return blurred_image;
}

PPM_Image *filter_sharpen_parallel(PPM_Image *image, Config config)
{
    PPM_Image *sharpened_image = ppm_image_create(image->width, image->height, image->max_color_value);
    if (!sharpened_image)
    {
        return NULL;
    }

    #pragma omp parallel for collapse(2) schedule(dynamic)
    for (size_t y = 0; y < image->height; ++y)
    {
        for (size_t x = 0; x < image->width; ++x)
        {
            size_t index = (y * image->width + x) * COLOR_CHANNELS;

            unsigned char r = sharpen_single_pixel(image, x, y, 0, config.m, config.threshold, config.sharpen_factor);
            unsigned char g = sharpen_single_pixel(image, x, y, 1, config.m, config.threshold, config.sharpen_factor);
            unsigned char b = sharpen_single_pixel(image, x, y, 2, config.m, config.threshold, config.sharpen_factor);

            sharpened_image->data[index]     = r;
            sharpened_image->data[index + 1] = g;
            sharpened_image->data[index + 2] = b;
        }
    }

    return sharpened_image;
}

PPM_Image *filter_grayscale_parallel(PPM_Image *image, Config config)
{
    (void)config;

    PPM_Image *grayscale_image = ppm_image_create(image->width, image->height, image->max_color_value);
    if (!grayscale_image)
    {
        return NULL;
    }

    #pragma omp parallel for
    for (size_t i = 0; i < image->pixel_count; ++i)
    {
        size_t index = i * COLOR_CHANNELS;

        unsigned char r = image->data[index];
        unsigned char g = image->data[index + 1];
        unsigned char b = image->data[index + 2];

        unsigned char gray_value = get_y_component(r, g, b);

        grayscale_image->data[index]     = gray_value;
        grayscale_image->data[index + 1] = gray_value;
        grayscale_image->data[index + 2] = gray_value;
    }

    return grayscale_image;
}
