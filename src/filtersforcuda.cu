#include <stdio.h>
#include <cuda_runtime.h>
#include <math.h>
#include "image.h"
#include "config.h"

#define COLOR_CHANNELS 3

__device__ unsigned char clamp_int(int x)
{
    if (x < 0) return 0;
    if (x > 255) return 255;
    return (unsigned char)x;
}

__device__ unsigned char get_y_component(unsigned char r, unsigned char g, unsigned char b)
{
    return (unsigned char)roundf(0.299f * r + 0.587f * g + 0.114f * b);
}

__device__ size_t get_varible_radius(unsigned char r, unsigned char g, unsigned char b, size_t m)
{
    size_t s = (size_t)r + (size_t)g + (size_t)b;
    return (s % m) + 1;
}

__global__ void kernel_grayscale(unsigned char *input, unsigned char *output, size_t width, size_t height)
{
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x >= width || y >= height) return;

    int idx = (y * width + x) * COLOR_CHANNELS;
    unsigned char r = input[idx];
    unsigned char g = input[idx + 1];
    unsigned char b = input[idx + 2];

    unsigned char gray = get_y_component(r, g, b);

    output[idx] = gray;
    output[idx + 1] = gray;
    output[idx + 2] = gray;
}

__global__ void kernel_blur_variable_radius(unsigned char *input, unsigned char *output, size_t width, size_t height, int radius)
{
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x >= width || y >= height) return;

    int idx = (y * width + x) * COLOR_CHANNELS;

    for (int c = 0; c < COLOR_CHANNELS; c++)
    {
        int sum = 0;
        int count = 0;

        for (int dy = -radius; dy <= radius; dy++)
        {
            for (int dx = -radius; dx <= radius; dx++)
            {
                int nx = min(max(x + dx, 0), (int)width - 1);
                int ny = min(max(y + dy, 0), (int)height - 1);
                int nidx = (ny * width + nx) * COLOR_CHANNELS + c;
                sum += input[nidx];
                count++;
            }
        }
        output[idx + c] = (unsigned char)(sum / count); 
    }
}

__global__ void kernel_sharpen(unsigned char *input, unsigned char *blurred, unsigned char *output,
                               size_t width, size_t height, int threshold, float factor)
{
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x >= width || y >= height) return;

    int idx = (y * width + x) * COLOR_CHANNELS;

    unsigned char y_orig = get_y_component(input[idx], input[idx + 1], input[idx + 2]);
    unsigned char y_blur = get_y_component(blurred[idx], blurred[idx + 1], blurred[idx + 2]);

    if (abs(y_orig - y_blur) > threshold)
    {
        for (int c = 0; c < COLOR_CHANNELS; c++)
        {
            unsigned char orig = input[idx + c];
            unsigned char blur = blurred[idx + c];
            int val = orig + (int)((orig - blur) * factor);
            output[idx + c] = clamp_int(val);
        }
    }
    else
    {
        for (int c = 0; c < COLOR_CHANNELS; c++)
        {
            output[idx + c] = input[idx + c];
        }
    }
}

extern "C" void cuda_filter_grayscale(PPM_Image *image, PPM_Image *output)
{
    unsigned char *d_input, *d_output;
    size_t img_size = image->width * image->height * COLOR_CHANNELS * sizeof(byte);

    cudaMalloc(&d_input, img_size);
    cudaMalloc(&d_output, img_size);
    cudaMemcpy(d_input, image->data, img_size, cudaMemcpyHostToDevice);

    dim3 block(32, 32);
    dim3 grid((image->width + block.x - 1) / block.x,
              (image->height + block.y - 1) / block.y);

    kernel_grayscale<<<grid, block>>>(d_input, d_output, image->width, image->height);
    cudaDeviceSynchronize();

    cudaMemcpy(output->data, d_output, img_size, cudaMemcpyDeviceToHost);

    cudaFree(d_input);
    cudaFree(d_output);
}

extern "C" void cuda_filter_blur(PPM_Image *image, PPM_Image *output, size_t m)
{
    unsigned char *d_input, *d_output;
    size_t img_size = image->width * image->height * COLOR_CHANNELS * sizeof(byte);

    cudaMalloc(&d_input, img_size);
    cudaMalloc(&d_output, img_size);

    cudaMemcpy(d_input, image->data, img_size, cudaMemcpyHostToDevice);
    
    dim3 block(32, 32);
    dim3 grid((image->width + block.x - 1) / block.x,
              (image->height + block.y - 1) / block.y);

    kernel_blur_variable_radius<<<grid, block>>>(d_input, d_output, image->width, image->height, m);

    cudaDeviceSynchronize();

    cudaMemcpy(output->data, d_output, img_size, cudaMemcpyDeviceToHost);

    cudaFree(d_input);
    cudaFree(d_output);
}

extern "C" void cuda_filter_sharpen(PPM_Image *image, PPM_Image *blurred, PPM_Image *output, Config config)
{
    unsigned char *d_input, *d_blur, *d_output;
    size_t img_size = image->width * image->height * COLOR_CHANNELS * sizeof(byte);

    cudaMalloc(&d_input, img_size);
    cudaMalloc(&d_blur, img_size);
    cudaMalloc(&d_output, img_size);

    cudaMemcpy(d_input, image->data, img_size, cudaMemcpyHostToDevice);
    cudaMemcpy(d_blur, blurred->data, img_size, cudaMemcpyHostToDevice);

    dim3 block(32, 32);
    dim3 grid((image->width + block.x - 1) / block.x,
              (image->height + block.y - 1) / block.y);

    kernel_sharpen<<<grid, block>>>(d_input, d_blur, d_output, image->width, image->height, config.threshold, config.sharpen_factor);
    cudaDeviceSynchronize();

    cudaMemcpy(output->data, d_output, img_size, cudaMemcpyDeviceToHost);

    cudaFree(d_input);
    cudaFree(d_blur);
    cudaFree(d_output);
}