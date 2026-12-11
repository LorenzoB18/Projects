/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** Recursive directory display
*/

#include "my_ls.h"
#include <sys/stat.h>

static int is_dot_directory(char *name)
{
    if (name[0] != '.')
        return 0;
    if (name[1] == '\0')
        return 1;
    return name[1] == '.' && name[2] == '\0';
}

static int is_subdirectory(char *directory, char *name)
{
    char full_path[4096];
    struct stat info;

    if (is_dot_directory(name))
        return 0;
    make_path(full_path, directory, name);
    if (stat(full_path, &info) == -1)
        return 0;
    return S_ISDIR(info.st_mode);
}

void display_subdirectories(char *path, entry_t *list,
    options_t *options)
{
    entry_t *current = list;
    char full_path[4096];

    while (current != NULL) {
        if (is_subdirectory(path, current->name)) {
            make_path(full_path, path, current->name);
            write(1, "\n", 1);
            display_directory(full_path, options);
        }
        current = current->next;
    }
}
