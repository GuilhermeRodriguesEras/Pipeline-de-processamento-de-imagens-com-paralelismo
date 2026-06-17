#ifndef FILTERSFORPTHREADS_H
#define FILTERSFORPTHREADS_H

#include "image.h"
#include "config.h"
#include "filters.h"

PPM_Image *filter_blur_pthreads(PPM_Image *image, Config config, size_t num_threads);
PPM_Image *filter_sharpen_pthreads(PPM_Image *image, Config config, size_t num_threads);
PPM_Image *filter_grayscale_pthreads(PPM_Image *image, Config config, size_t num_threads);


#endif
