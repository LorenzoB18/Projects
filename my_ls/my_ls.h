/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** Header
*/

#ifndef MY_LS_H
    #define MY_LS_H

    #include <unistd.h>
    #include "entry.h"

typedef struct options_s {
    int show_all;
    int show_l;
    char **paths;
    int path_count;
    int show_recursive;
    int sort_time;
} options_t;

int parse_options(int argc, char **argv, options_t *options);
int list_directory(options_t *options);
int display_directory(char *path, options_t *options);
void display_subdirectories(char *path, entry_t *list,
    options_t *options);
void write_text(char *text);
void write_number(unsigned long long number);
void make_path(char *full_path, char *directory, char *name);
void print_entry(char *directory, char *name, options_t *options);
void print_long(char *full_path, char *name);
entry_t *add_entry(entry_t *list, char *name);
void sort_entries(entry_t *list, char *directory);
void free_entries(entry_t *list);

#endif
