#include "config.h"

#include <stdlib.h>
#include <stdio.h>

Config config_parse_args(int argc, char *argv[])
{
    Config config = {0};

    if (argc < 5)
    {
        fprintf(stderr, "Usage: %s <input_file::string> <output_file::string> <m::int> <threshold::int> <sharpen_factor::float>\n", argv[0]);
        return config;
    }

    config.input_file = argv[1];
    config.output_file = argv[2];
    config.m = (size_t)atoi(argv[3]);
    config.threshold = (unsigned char)atoi(argv[4]);
    config.sharpen_factor = (float)atof(argv[5]);

    return config;
}

const char *config_consume_argument(int *argc, char ***argv)
{
    if (*argc <= 1)
    {
        return NULL;
    }

    const char *arg = (*argv)[1];

    (*argv)++;
    (*argc)--;

    return arg;
}
