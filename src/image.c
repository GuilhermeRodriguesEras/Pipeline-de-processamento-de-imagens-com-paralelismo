#include "image.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

PPM_Image *ppm_image_create(size_t width, size_t height, size_t max_color_value)
{
    PPM_Image *image = malloc(sizeof(PPM_Image));
    if (!image)
    {
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->max_color_value = max_color_value;
    image->pixel_count = width * height;

    image->data = malloc(width * height * COLOR_CHANNELS * sizeof(byte));
    if (!image->data)
    {
        free(image);
        return NULL;
    }

    return image;
}

void ppm_image_destroy(PPM_Image *image)
{
    if (image)
    {
        if (image->data)
        {
            free(image->data);
        }

        free(image);
    }
}

static int ppm_image_read_header(FILE *file, PPM_Image *image)
{
    char format[3];
    if (fscanf(file, "%2s\n", format) != 1 || strncmp(format, MAGIC_HEADER, MAGIC_HEADER_LENGTH) != 0)
    {
        return INVALID_FILE_FORMAT;
    }

    if (fscanf(file, "%zu %zu\n", &image->width, &image->height) != 2)
    {
        return INVALID_FILE_FORMAT;
    }

    if (fscanf(file, "%zu\n", &image->max_color_value) != 1)
    {
        return INVALID_FILE_FORMAT;
    }

    image->data = malloc(image->width * image->height * COLOR_CHANNELS * sizeof(byte));
    if (!image->data)
    {
        ppm_image_destroy(image);
        return INVALID_FILE_FORMAT;
    }

    return HEADER_READ_OK;
}

static unsigned char normalize_color_value(unsigned long long value, size_t max_color_value)
{
    if (max_color_value != 255)
    {
        return (unsigned char)round((value * 255) / max_color_value);
    }

    return (unsigned char)value;
}

PPM_Image *ppm_image_load_from_file(const char *filename)
{
    FILE *file = fopen(filename, "rb");
    if (!file)
    {
        return NULL;
    }

    PPM_Image *image = malloc(sizeof(PPM_Image));
    if (!image)
    {
        fclose(file);
        return NULL;
    }

    int result = ppm_image_read_header(file, image);
    if (result != HEADER_READ_OK)
    {
        ppm_image_destroy(image);
        fclose(file);

        return NULL;
    }

    image->pixel_count = image->width * image->height;
    for (size_t i = 0; i < image->pixel_count; ++i)
    {
        unsigned long long r, g, b;
        if (fscanf(file, "%llu %llu %llu\n", &r, &g, &b) != 3)
        {
            ppm_image_destroy(image);
            fclose(file);
            return NULL;
        }

        image->data[i * COLOR_CHANNELS] = normalize_color_value(r, image->max_color_value);
        image->data[i * COLOR_CHANNELS + 1] = normalize_color_value(g, image->max_color_value);
        image->data[i * COLOR_CHANNELS + 2] = normalize_color_value(b, image->max_color_value);
    }

    image->max_color_value = 255;
    fclose(file);

    return image;
}

int ppm_image_save_to_file(const PPM_Image *image, const char *filename)
{
    if (!image || !image->data || image->width <= 0 || image->height <= 0 || image->max_color_value <= 0)
    {
        return INVALID_FILE_FORMAT;
    }

    FILE *file = fopen(filename, "wb");
    if (!file)
    {
        return FILE_NOT_FOUND;
    }

    fprintf(file, "%s\n%zu %zu\n%zu\n", MAGIC_HEADER, image->width, image->height, image->max_color_value);
    for (size_t i = 0; i < image->pixel_count; ++i)
    {
        fprintf(file, "%hhu %hhu %hhu\n", image->data[i * COLOR_CHANNELS],
                image->data[i * COLOR_CHANNELS + 1],
                image->data[i * COLOR_CHANNELS + 2]);
    }

    fclose(file);
    return FILE_WRITE_OK;
}

int ppm_image_copy_data(const PPM_Image *src, PPM_Image *dest)
{
    if (!src || !dest || !src->data)
    {
        return COPY_ERROR_NULL_POINTER;
    }

    if (src->width != dest->width)
    {
        return COPY_ERROR_MISMATCHED_WIDTH;
    }

    if (src->height != dest->height)
    {
        return COPY_ERROR_MISMATCHED_HEIGHT;
    }

    if (src->max_color_value != dest->max_color_value)
    {
        return COPY_ERROR_MISMATCHED_MAX_COLOR_VALUE;
    }

    size_t data_size = src->width * src->height * COLOR_CHANNELS * sizeof(byte);
    memcpy(dest->data, src->data, data_size);

    return COPY_OK;
}

PPM_Image *ppm_image_subtract(const PPM_Image *a, const PPM_Image *b)
{
    if (!a || !b || !a->data || !b->data)
    {
        return NULL;
    }

    if (a->width != b->width || a->height != b->height || a->max_color_value != b->max_color_value)
    {
        return NULL;
    }

    PPM_Image *result = ppm_image_create(a->width, a->height, a->max_color_value);
    if (!result)
    {
        return NULL;
    }

    for (size_t i = 0; i < a->pixel_count; ++i)
    {
        for (size_t j = 0; j < COLOR_CHANNELS; ++j)
        {
            int diff = (int)a->data[i * COLOR_CHANNELS + j] - (int)b->data[i * COLOR_CHANNELS + j];
            result->data[i * COLOR_CHANNELS + j] = abs(diff);
        }
    }

    return result;
}
