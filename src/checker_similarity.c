#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "image.h"

/* ---- Função para calcular similaridade ---- */
double ppm_image_similarity(const PPM_Image *a, const PPM_Image *b)
{
    if (!a || !b || !a->data || !b->data)
    {
        return 0.0;
    }

    if (a->width != b->width || a->height != b->height)
    {
        fprintf(stderr, "Erro: imagens com tamanhos diferentes!\n");
        return 0.0;
    }

    unsigned long long diff_sum = 0;
    unsigned long long max_diff = (unsigned long long)a->pixel_count * COLOR_CHANNELS * 255ULL;

    for (size_t i = 0; i < a->pixel_count * COLOR_CHANNELS; i++)
    {
        diff_sum += abs((int)a->data[i] - (int)b->data[i]);
    }

    double similarity = 100.0 * (1.0 - ((double)diff_sum / (double)max_diff));
    if (similarity < 0.0)
        similarity = 0.0;
    return similarity;
}

/* ---- Programa principal ---- */
int main(int argc, char *argv[])
{
    if (argc != 5)
    {
        fprintf(stderr, "Uso: %s img1.ppm img2.ppm img3.ppm img4.ppm\n", argv[0]);
        return 1;
    }

    // Carregar imagens
    PPM_Image *imgs[4];
    for (int i = 0; i < 4; i++)
    {
        imgs[i] = ppm_image_load_from_file(argv[i + 1]);
        if (!imgs[i])
        {
            fprintf(stderr, "Erro ao carregar imagem %s\n", argv[i + 1]);
            for (int j = 0; j < i; j++) ppm_image_destroy(imgs[j]);
            return 1;
        }
    }

    // Comparar todos os pares possíveis (6 no total)
    printf("Similaridade entre imagens:\n");
    for (int i = 0; i < 4; i++)
    {
        for (int j = i + 1; j < 4; j++)
        {
            double sim = ppm_image_similarity(imgs[i], imgs[j]);
            printf("Imagem %d vs Imagem %d: %.2f%% iguais\n", i+1, j+1, sim);
        }
    }

    // Liberar memória
    for (int i = 0; i < 4; i++)
    {
        ppm_image_destroy(imgs[i]);
    }

    return 0;
}
