/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** Read options
*/

#include "my_ls.h"
#include <stdlib.h>

static int check_option(char option, options_t *options)
{
    switch (option) {
        case 'a':
            options->show_all = 1;
            break;
        case 'l':
            options->show_l = 1;
            break;
        case 'R':
            options->show_recursive = 1;
            break;
        case 't':
            options->sort_time = 1;
            break;
        default:
            return 84;
    }
    return 0;
}

static int read_flags(char *arg, options_t *options)
{
    int i = 1;

    while (arg[i] != '\0') {
        if (check_option(arg[i], options) == 84)
            return 84;
        i++;
    }
    return 0;
}

static int add_path(char *path, options_t *options)
{
    options->paths[options->path_count] = path;
    options->path_count++;
    return 0;
}

static int read_argument(char *arg, options_t *options)
{
    if (arg[0] == '-' && arg[1] != '\0')
        return read_flags(arg, options);
    return add_path(arg, options);
}

static int allocate_paths(int argc, options_t *options)
{
    options->paths = malloc(sizeof(char *) * argc);
    if (options->paths == NULL)
        return 84;
    return 0;
}

static void set_default_path(options_t *options)
{
    if (options->path_count == 0)
        add_path(".", options);
}

int parse_options(int argc, char **argv, options_t *options)
{
    int i = 1;

    if (allocate_paths(argc, options) == 84)
        return 84;
    while (i < argc) {
        if (read_argument(argv[i], options) == 84) {
            free(options->paths);
            return 84;
        }
        i++;
    }
    set_default_path(options);
    return 0;
}

void write_text(char *text)
{
    int i = 0;

    while (text[i] != '\0') {
        write(1, &text[i], 1);
        i++;
    }
}
