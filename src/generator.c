#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <time.h>
#include <string.h>

#include "image.h"

#define DEFAULT_MAX_COLOR_VALUE 255
#define DEFAULT_WIDTH 800
#define DEFAULT_HEIGHT 600
#define DEFAULT_BLOCK_SIZE 16
#define DEFAULT_IMAGE_MODE IMAGE_GENERATION_MODE_RANDOM

typedef enum ImageGenerationMode
{
    IMAGE_GENERATION_MODE_RANDOM,
    IMAGE_GENERATION_MODE_GRADIENT,
    IMAGE_GENERATION_MODE_CHECKERBOARD
} ImageGenerationMode;

typedef struct Config
{
    const char *output_file;

    size_t max_color_value;
    size_t width;
    size_t height;
    size_t block_size;
    ImageGenerationMode mode;
} Config;

static Config config_parse_args(int argc, char *argv[])
{
    Config config = {0};

    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <input_file> [width] [height] [max_color_value]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    config.output_file = argv[1];
    config.width = (argc > 2) ? strtoul(argv[2], NULL, 10) : DEFAULT_WIDTH;
    config.height = (argc > 3) ? strtoul(argv[3], NULL, 10) : DEFAULT_HEIGHT;
    config.max_color_value = (argc > 4) ? strtoul(argv[4], NULL, 10) : DEFAULT_MAX_COLOR_VALUE;
    config.block_size = (argc > 5) ? strtoul(argv[5], NULL, 10) : DEFAULT_BLOCK_SIZE;

    config.mode = DEFAULT_IMAGE_MODE;
    if (strncmp(argv[6], "random", 7) == 0)
    {
        config.mode = IMAGE_GENERATION_MODE_RANDOM;
    }
    else if (strncmp(argv[6], "gradient", 8) == 0)
    {
        config.mode = IMAGE_GENERATION_MODE_GRADIENT;
    }
    else if (strncmp(argv[6], "checkerboard", 12) == 0)
    {
        config.mode = IMAGE_GENERATION_MODE_CHECKERBOARD;
    }
    else
    {
        fprintf(stderr, "Unknown image generation mode: %s\n", argv[6]);
        exit(EXIT_FAILURE);
    }

    printf("Output file: %s\n", config.output_file);
    printf("Image dimensions: %zux%zu\n", config.width, config.height);
    printf("Max color value: %zu\n", config.max_color_value);
    printf("Block size (for checkerboard): %zu\n", config.block_size);
    printf("Image generation mode: %s\n",
           (config.mode == IMAGE_GENERATION_MODE_RANDOM) ? "random" : (config.mode == IMAGE_GENERATION_MODE_GRADIENT)   ? "gradient"
                                                                  : (config.mode == IMAGE_GENERATION_MODE_CHECKERBOARD) ? "checkerboard"
                                                                                                                        : "unknown");

    srand((unsigned int)time(NULL));

    if (config.width == 0 || config.height == 0 || config.max_color_value == 0)
    {
        fprintf(stderr, "Invalid image dimensions or max color value.\n");
        exit(EXIT_FAILURE);
    }

    return config;
}

int main(int argc, char *argv[])
{
    Config config = config_parse_args(argc, argv);
    PPM_Image *image = ppm_image_create(config.width, config.height, config.max_color_value);
    if (!image)
    {
        fprintf(stderr, "Failed to create image with width: %zu, height: %zu, max_color_value: %zu\n",
                config.width, config.height, config.max_color_value);
        return EXIT_FAILURE;
    }

    if (config.mode == IMAGE_GENERATION_MODE_RANDOM)
    {
        for (size_t i = 0; i < image->pixel_count; ++i)
        {
            image->data[i] = rand() % (config.max_color_value + 1);
        }
    }
    else if (config.mode == IMAGE_GENERATION_MODE_GRADIENT)
    {
        for (size_t y = 0; y < image->height; ++y)
        {
            for (size_t x = 0; x < image->width; ++x)
            {
                size_t index = (y * image->width + x) * 3;

                image->data[index] = (x * config.max_color_value) / image->width;                             // Red
                image->data[index + 1] = (y * config.max_color_value) / image->height;                        // Green
                image->data[index + 2] = ((x + y) * config.max_color_value) / (image->width + image->height); // Blue
            }
        }
    }
    else if (config.mode == IMAGE_GENERATION_MODE_CHECKERBOARD)
    {
        for (size_t y = 0; y < image->height; ++y)
        {
            for (size_t x = 0; x < image->width; ++x)
            {
                size_t index = (y * image->width + x) * 3;

                int block_x = (x / config.block_size) % 2;
                int block_y = (y / config.block_size) % 2;

                if (block_x == block_y)
                {
                    image->data[index] = config.max_color_value;     // Red
                    image->data[index + 1] = config.max_color_value; // Green
                    image->data[index + 2] = config.max_color_value; // Blue
                }
                else
                {
                    image->data[index] = 0;     // Red
                    image->data[index + 1] = 0; // Green
                    image->data[index + 2] = 0; // Blue
                }
            }
        }
    }

    if (ppm_image_save_to_file(image, config.output_file) != FILE_WRITE_OK)
    {
        fprintf(stderr, "Failed to save image to file: %s\n", config.output_file);
        ppm_image_destroy(image);

        return EXIT_FAILURE;
    }

    ppm_image_destroy(image);
    return 0;
}
