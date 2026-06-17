#include "filters.h"

#include <math.h>
#include <stdio.h>

static inline unsigned char clamp_int(int x)
{
    if (x < 0)
    {
        return 0;
    }

    if (x > 255)
    {
        return 255;
    }

    return (unsigned char)x;
}

unsigned char get_y_component(unsigned char r, unsigned char g, unsigned char b)
{
    return (unsigned char)round(0.299 * r + 0.587 * g + 0.114 * b);
}

size_t get_varible_radius(unsigned char red, unsigned char green, unsigned char blue, size_t m)
{
    size_t s = (size_t)red + (size_t)green + (size_t)blue;
    size_t radius = (s % m) + 1;

    return radius;
}

unsigned char blur_single_pixel(const PPM_Image *image, int x, int y, unsigned char channel, int radius)
{
    long sum = 0;
    int count = 0;

    for (int dy = -radius; dy <= radius; ++dy)
    {
        for (int dx = -radius; dx <= radius; ++dx)
        {
            int nx = x + dx;
            int ny = y + dy;

            // Clamp border
            if (nx < 0)
            {
                nx = 0;
            }

            if (ny < 0)
            {
                ny = 0;
            }

            if ((size_t)nx >= image->width)
            {
                nx = image->width - 1;
            }

            if ((size_t)ny >= image->height)
            {
                ny = image->height - 1;
            }

            size_t index = (ny * image->width + nx) * COLOR_CHANNELS;
            sum += image->data[index + channel];
            count++;
        }
    }

    return (unsigned char)((sum + count / 2) / count);
}

PPM_Image *filter_blur(PPM_Image *image, Config config)
{
    PPM_Image *blurred_image = ppm_image_create(image->width, image->height, image->max_color_value);
    if (!blurred_image)
    {
        return NULL;
    }

    for (size_t y = 0; y < image->height; ++y)
    {
        for (size_t x = 0; x < image->width; ++x)
        {
            size_t index = (y * image->width + x) * COLOR_CHANNELS;
            unsigned char r = image->data[index];
            unsigned char g = image->data[index + 1];
            unsigned char b = image->data[index + 2];

            size_t radius = get_varible_radius(r, g, b, config.m);

            blurred_image->data[index] = blur_single_pixel(image, x, y, 0, radius);
            blurred_image->data[index + 1] = blur_single_pixel(image, x, y, 1, radius);
            blurred_image->data[index + 2] = blur_single_pixel(image, x, y, 2, radius);
        }
    }

    return blurred_image;
}

unsigned char sharpen_single_pixel(const PPM_Image *image, int x, int y, unsigned char channel, int radius, int threshold, float sharpen_factor)
{
    unsigned char red = image->data[(y * image->width + x) * COLOR_CHANNELS];
    unsigned char blurred_value = blur_single_pixel(image, x, y, channel, radius);

    if (red > threshold)
    {
        unsigned char original_channel_value = image->data[(y * image->width + x) * COLOR_CHANNELS + channel];
        int value = clamp_int(original_channel_value + (int)((original_channel_value - blurred_value) * sharpen_factor));

        return (unsigned char)value;
    }

    return blurred_value;
}

PPM_Image *filter_sharpen(PPM_Image *image, Config config)
{
    PPM_Image *sharpened_image = ppm_image_create(image->width, image->height, image->max_color_value);
    if (!sharpened_image)
    {
        return NULL;
    }

    for (size_t y = 0; y < image->height; ++y)
    {
        for (size_t x = 0; x < image->width; ++x)
        {
            size_t index = (y * image->width + x) * COLOR_CHANNELS;

            unsigned char r = sharpen_single_pixel(image, x, y, 0, config.m, config.threshold, config.sharpen_factor);
            unsigned char g = sharpen_single_pixel(image, x, y, 1, config.m, config.threshold, config.sharpen_factor);
            unsigned char b = sharpen_single_pixel(image, x, y, 2, config.m, config.threshold, config.sharpen_factor);

            sharpened_image->data[index] = r;
            sharpened_image->data[index + 1] = g;
            sharpened_image->data[index + 2] = b;
        }
    }

    return sharpened_image;
}

PPM_Image *filter_grayscale(PPM_Image *image, Config config)
{
    (void)config;

    PPM_Image *grayscale_image = ppm_image_create(image->width, image->height, image->max_color_value);
    if (!grayscale_image)
    {
        return NULL;
    }

    for (size_t i = 0; i < image->pixel_count; ++i)
    {
        size_t index = i * COLOR_CHANNELS;

        unsigned char r = image->data[index];
        unsigned char g = image->data[index + 1];
        unsigned char b = image->data[index + 2];

        unsigned char gray_value = get_y_component(r, g, b);

        grayscale_image->data[index] = gray_value;
        grayscale_image->data[index + 1] = gray_value;
        grayscale_image->data[index + 2] = gray_value;
    }

    return grayscale_image;
}
