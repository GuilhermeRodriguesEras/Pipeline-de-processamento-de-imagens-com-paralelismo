#ifndef FILTERSFOROPENMP_H
#define FILTERSFOROPENMP_H

#include <stddef.h>
#include "image.h"
#include "config.h"

unsigned char clamp_int(int x);
unsigned char get_y_component(unsigned char r, unsigned char g, unsigned char b);
size_t get_varible_radius(unsigned char red, unsigned char green, unsigned char blue, size_t m);

unsigned char blur_single_pixel(const PPM_Image *image, int x, int y, unsigned char channel, int radius);
unsigned char sharpen_single_pixel(const PPM_Image *image, int x, int y, unsigned char channel,
                                   int radius, int threshold, float sharpen_factor);

PPM_Image *filter_blur_parallel(PPM_Image *image, Config config);
PPM_Image *filter_sharpen_parallel(PPM_Image *image, Config config);
PPM_Image *filter_grayscale_parallel(PPM_Image *image, Config config);

#endif
