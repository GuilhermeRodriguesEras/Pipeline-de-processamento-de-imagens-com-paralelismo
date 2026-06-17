#ifndef FILTERSFORCUDA_H
#define FILTERSFORCUDA_H

#include "image.h"
#include "config.h"

#ifdef __cplusplus
extern "C" {
#endif

void cuda_filter_grayscale(PPM_Image *image, PPM_Image *output);
void cuda_filter_blur(PPM_Image *image, PPM_Image *output, size_t radius);
void cuda_filter_sharpen(PPM_Image *image, PPM_Image *blurred, PPM_Image *output, Config config);

#ifdef __cplusplus
}
#endif

#endif