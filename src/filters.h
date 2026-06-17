#ifndef FILTERS_H
#define FILTERS_H

#include <stddef.h>
#include "image.h"
#include "config.h"

typedef PPM_Image *(*FilterFunction)(PPM_Image *image, Config config);

unsigned char get_y_component(unsigned char r, unsigned char g, unsigned char b);
size_t get_varible_radius(unsigned char red, unsigned char green, unsigned char blue, size_t m);

PPM_Image *filter_blur(PPM_Image *image, Config config);
PPM_Image *filter_sharpen(PPM_Image *image, Config config);
PPM_Image *filter_grayscale(PPM_Image *image, Config config);

unsigned char blur_single_pixel(const PPM_Image *image, int x, int y, unsigned char channel, int radius);
unsigned char sharpen_single_pixel(const PPM_Image *image, int x, int y, unsigned char channel, int radius, int threshold, float sharpen_factor);

#endif
