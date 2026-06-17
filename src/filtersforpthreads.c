#include "filtersforpthreads.h"
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include "filters.h"
#include "image.h"
#include "config.h"

typedef struct {
    size_t start_row;
    size_t end_row;
    const PPM_Image *input_image;
    PPM_Image *output_image;
    Config config;
} ThreadData;

void *blur_worker(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    for (size_t y = data->start_row; y < data->end_row; ++y) {
        for (size_t x = 0; x < data->input_image->width; ++x) {
            size_t index = (y * data->input_image->width + x) * COLOR_CHANNELS;
            
            unsigned char r = data->input_image->data[index];
            unsigned char g = data->input_image->data[index + 1];
            unsigned char b = data->input_image->data[index + 2];

            size_t radius = get_varible_radius(r, g, b, data->config.m);

            data->output_image->data[index]     = blur_single_pixel(data->input_image, x, y, 0, radius);
            data->output_image->data[index + 1] = blur_single_pixel(data->input_image, x, y, 1, radius);
            data->output_image->data[index + 2] = blur_single_pixel(data->input_image, x, y, 2, radius);
        }
    }
    return NULL;
}

void *sharpen_worker(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    for (size_t y = data->start_row; y < data->end_row; ++y) {
        for (size_t x = 0; x < data->input_image->width; ++x) {
            size_t index = (y * data->input_image->width + x) * COLOR_CHANNELS;
            
            unsigned char r = sharpen_single_pixel(data->input_image, x, y, 0, data->config.m, data->config.threshold, data->config.sharpen_factor);
            unsigned char g = sharpen_single_pixel(data->input_image, x, y, 1, data->config.m, data->config.threshold, data->config.sharpen_factor);
            unsigned char b = sharpen_single_pixel(data->input_image, x, y, 2, data->config.m, data->config.threshold, data->config.sharpen_factor);

            data->output_image->data[index]     = r;
            data->output_image->data[index + 1] = g;
            data->output_image->data[index + 2] = b;
        }
    }
    return NULL;
}

void *grayscale_worker(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    for (size_t y = data->start_row; y < data->end_row; ++y) {
        for (size_t x = 0; x < data->input_image->width; ++x) {
             size_t index = (y * data->input_image->width + x) * COLOR_CHANNELS;
            
            unsigned char r = data->input_image->data[index];
            unsigned char g = data->input_image->data[index + 1];
            unsigned char b = data->input_image->data[index + 2];

            unsigned char gray_value = get_y_component(r, g, b);

            data->output_image->data[index]     = gray_value;
            data->output_image->data[index + 1] = gray_value;
            data->output_image->data[index + 2] = gray_value;
        }
    }
    return NULL;
}

PPM_Image *apply_filter_pthreads(PPM_Image *image, Config config, size_t num_threads_input, void *(*worker_function)(void *)) {
    PPM_Image *output_image = ppm_image_create(image->width, image->height, image->max_color_value);
    if (!output_image) {
        return NULL;
    }

    size_t num_threads = num_threads_input;
    pthread_t *threads = malloc(num_threads * sizeof(pthread_t));
    ThreadData *thread_data = malloc(num_threads * sizeof(ThreadData));

    size_t rows_per_thread = image->height / num_threads;
    size_t remaining_rows = image->height % num_threads;

    for (size_t i = 0; i < num_threads; ++i) {
        thread_data[i].start_row = i * rows_per_thread;
        thread_data[i].end_row = (i + 1) * rows_per_thread;
        thread_data[i].input_image = image;
        thread_data[i].output_image = output_image;
        thread_data[i].config = config;

        if (i == num_threads - 1) {
            thread_data[i].end_row += remaining_rows;
        }

        pthread_create(&threads[i], NULL, worker_function, &thread_data[i]);
    }

    for (size_t i = 0; i < num_threads; ++i) {
        pthread_join(threads[i], NULL);
    }

    free(threads);
    free(thread_data);

    return output_image;
}

PPM_Image *filter_blur_pthreads(PPM_Image *image, Config config, size_t num_threads) {
    return apply_filter_pthreads(image, config, num_threads, blur_worker);
}

PPM_Image *filter_sharpen_pthreads(PPM_Image *image, Config config, size_t num_threads) {
    return apply_filter_pthreads(image, config, num_threads, sharpen_worker);
}

PPM_Image *filter_grayscale_pthreads(PPM_Image *image, Config config, size_t num_threads) {
    return apply_filter_pthreads(image, config, num_threads, grayscale_worker);
}