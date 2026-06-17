#ifndef CONFIG_H
#define CONFIG_H

#include <stddef.h>

typedef struct Config
{
    const char *input_file;
    const char *output_file;

    size_t m;
    unsigned char threshold;
    float sharpen_factor;
} Config;

#ifdef __cplusplus
extern "C" {
#endif

Config config_parse_args(int argc, char *argv[]);

const char *config_consume_argument(int *argc, char ***argv);

#ifdef __cplusplus
}
#endif

#endif
