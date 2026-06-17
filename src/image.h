#ifndef IMAGE_H
#define IMAGE_H

#include <stddef.h>

#define COLOR_CHANNELS 3
#define MAGIC_HEADER "P3"
#define MAGIC_HEADER_LENGTH 2

#define INVALID_FILE_FORMAT -1
#define FILE_NOT_FOUND -2
#define HEADER_READ_OK 0
#define FILE_WRITE_OK 0

#define COPY_OK 1
#define COPY_ERROR_MISMATCHED_WIDTH -3
#define COPY_ERROR_MISMATCHED_HEIGHT -4
#define COPY_ERROR_MISMATCHED_MAX_COLOR_VALUE -5
#define COPY_ERROR_NULL_POINTER -6

typedef unsigned char byte;

typedef struct PPM_Image
{
    size_t width;
    size_t height;
    size_t max_color_value;
    size_t pixel_count;

    byte *data;
} PPM_Image;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Creates a new PPM image with the specified width, height, and maximum color value.
 * Returns a pointer to the newly created image, or NULL if memory allocation fails.
 *
 * @param width The width of the image.
 * @param height The height of the image.
 * @param max_color_value The maximum color value for the image.
 *
 * @return A pointer to the created PPM_Image, or NULL on failure.
 */
PPM_Image *ppm_image_create(size_t width, size_t height, size_t max_color_value);

/**
 * Destroys a PPM image, freeing its allocated memory.
 *
 * @param image A pointer to the PPM_Image to be destroyed. If NULL, no action is taken.
 */
void ppm_image_destroy(PPM_Image *image);

/**
 * Loads a PPM image from a file. If the provided image max_color_value is greater than 255,
 * it normalizes the color values to fit within the range of 0-255.
 *
 * @param filename The name of the file to load the image from.
 *
 * @return A pointer to the loaded PPM_Image, or NULL if loading fails.
 */
PPM_Image *ppm_image_load_from_file(const char *filename);

/**
 * Saves a PPM image to a file in the P3 format.
 *
 * @param image A pointer to the PPM_Image to be saved.
 * @param filename The name of the file to save the image to.
 *
 * @return FILE_WRITE_OK on success, or an error code on failure.
 */
int ppm_image_save_to_file(const PPM_Image *image, const char *filename);

int ppm_image_copy_data(const PPM_Image *src, PPM_Image *dest);

PPM_Image *ppm_image_subtract(const PPM_Image *a, const PPM_Image *b);

#ifdef __cplusplus
}
#endif

#endif
