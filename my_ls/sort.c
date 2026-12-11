/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** Sort directory entries
*/

#include "my_ls.h"
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>

static time_t get_modification_time(char *directory, char *name)
{
    char full_path[4096];
    struct stat info;

    make_path(full_path, directory, name);
    if (stat(full_path, &info) == -1)
        return 0;
    return info.st_mtime;
}

static entry_t *create_entry(char *name)
{
    entry_t *new_entry;
    int i = 0;

    new_entry = malloc(sizeof(entry_t));
    if (new_entry == NULL)
        return NULL;
    for (; name[i] != '\0'; i++);
    new_entry->name = malloc(i + 1);
    if (new_entry->name == NULL) {
        free(new_entry);
        return NULL;
    }
    i = 0;
    while (name[i] != '\0') {
        new_entry->name[i] = name[i];
        i++;
    }
    new_entry->name[i] = '\0';
    new_entry->next = NULL;
    return new_entry;
}

entry_t *add_entry(entry_t *list, char *name)
{
    entry_t *new_entry = create_entry(name);
    entry_t *current = list;

    if (new_entry == NULL)
        return list;
    if (list == NULL)
        return new_entry;
    while (current->next != NULL)
        current = current->next;
    current->next = new_entry;
    return list;
}

static void swap_names(entry_t *first, entry_t *second)
{
    char *temp = first->name;

    first->name = second->name;
    second->name = temp;
}

static void compare_entries(entry_t *current, char *directory)
{
    entry_t *other = current->next;

    while (other != NULL) {
        if (get_modification_time(directory, current->name)
            < get_modification_time(directory, other->name))
            swap_names(current, other);
        other = other->next;
    }
}

void sort_entries(entry_t *list, char *directory)
{
    entry_t *current = list;

    while (current != NULL) {
        compare_entries(current, directory);
        current = current->next;
    }
}

void free_entries(entry_t *list)
{
    entry_t *next;

    while (list != NULL) {
        next = list->next;
        free(list->name);
        free(list);
        list = next;
    }
}
