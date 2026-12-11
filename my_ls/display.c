/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** Display directory contents
*/

#include "my_ls.h"
#include <dirent.h>
#include <sys/stat.h>

static entry_t *read_directory(DIR *dir, options_t *options)
{
    struct dirent *entry;
    entry_t *list = NULL;

    entry = readdir(dir);
    while (entry != NULL) {
        if (options->show_all || entry->d_name[0] != '.')
            list = add_entry(list, entry->d_name);
        entry = readdir(dir);
    }
    return list;
}

static void print_entries(entry_t *list, char *path,
    options_t *options)
{
    entry_t *current = list;

    while (current != NULL) {
        print_entry(path, current->name, options);
        current = current->next;
    }
    if (!options->show_l)
        write(1, "\n", 1);
}

int display_directory(char *path, options_t *options)
{
    DIR *dir = opendir(path);
    entry_t *list;

    if (dir == NULL) {
        write(2, "my_ls: cannot open directory\n", 29);
        return 84;
    }
    if (options->show_recursive) {
        write_text(path);
        write(1, ":\n", 2);
    }
    list = read_directory(dir, options);
    closedir(dir);
    if (options->sort_time)
        sort_entries(list, path);
    print_entries(list, path, options);
    if (options->show_recursive)
        display_subdirectories(path, list, options);
    free_entries(list);
    return 0;
}

static int display_file(char *path, options_t *options)
{
    struct stat info;

    if (stat(path, &info) == -1) {
        write(2, "my_ls: cannot access file\n", 26);
        return 84;
    }
    if (options->show_l)
        print_long(path, path);
    else {
        write_text(path);
        write(1, "\n", 1);
    }
    return 0;
}

static int display_path(char *path, options_t *options)
{
    struct stat info;

    if (stat(path, &info) == -1) {
        write(2, "my_ls: cannot access file\n", 26);
        return 84;
    }
    if (S_ISDIR(info.st_mode))
        return display_directory(path, options);
    return display_file(path, options);
}

int list_directory(options_t *options)
{
    int i = 0;
    int result = 0;

    while (i < options->path_count) {
        if (display_path(options->paths[i], options) == 84)
            result = 84;
        i++;
    }
    return result;
}
