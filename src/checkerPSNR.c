#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "image.h"

#define PSNR_THRESHOLD 40.0

static double mse(PPM_Image *a, PPM_Image *b)
{
    double sum = 0.0;

    size_t limit = a->pixel_count * COLOR_CHANNELS;
    for (size_t i = 0; i < limit; ++i)
    {
        int diff = (int)a->data[i] - (int)b->data[i];
        sum += diff * diff;
    }

    return sum / limit;
}

static double psnr(double mse_value, size_t max_color_value)
{
    if (mse_value == 0)
    {
        return HUGE_VALF;
    }

    return 20.0 * log10((double)max_color_value / sqrt(mse_value));
}

int main(int argc, char *argv[])
{
    if (argc < 4)
    {
        fprintf(stderr, "Usage: %s <original.ppm> <input.ppm> <input.ppm>\n", argv[0]);
        return EXIT_FAILURE;
    }

    PPM_Image *original = ppm_image_load_from_file(argv[1]);
    if (!original)
    {
        fprintf(stderr, "Error: Could not load original image '%s'\n", argv[1]);
        return EXIT_FAILURE;
    }

    PPM_Image *input1 = ppm_image_load_from_file(argv[2]);
    if (!input1)
    {
        fprintf(stderr, "Error: Could not load input image '%s'\n", argv[2]);
        ppm_image_destroy(original);

        return EXIT_FAILURE;
    }

    PPM_Image *input2 = ppm_image_load_from_file(argv[3]);
    if (!input2)
    {
        fprintf(stderr, "Error: Could not load input image '%s'\n", argv[3]);
        ppm_image_destroy(original);
        ppm_image_destroy(input1);

        return EXIT_FAILURE;
    }

    PPM_Image *result1 = ppm_image_subtract(original, input1);
    if (!result1)
    {
        fprintf(stderr, "Error: Could not subtract images\n");
        ppm_image_destroy(original);
        ppm_image_destroy(input1);
        ppm_image_destroy(input2);

        return EXIT_FAILURE;
    }

    PPM_Image *result2 = ppm_image_subtract(original, input2);
    if (!result2)
    {
        fprintf(stderr, "Error: Could not subtract images\n");
        ppm_image_destroy(original);
        ppm_image_destroy(input1);
        ppm_image_destroy(input2);
        ppm_image_destroy(result1);

        return EXIT_FAILURE;
    }

    double mse_value = mse(result1, result2);
    double psnr_value = psnr(mse_value, original->max_color_value);

    printf("MSE: %.2f\n", mse_value);
    printf("PSNR: %.2f dB\n", psnr_value);

    fprintf(stdout, "Images are %s\n", psnr_value >= PSNR_THRESHOLD ? "similar" : "different");

    ppm_image_destroy(original);
    ppm_image_destroy(input1);
    ppm_image_destroy(input2);
    ppm_image_destroy(result1);
    ppm_image_destroy(result2);

    return 0;
}
