/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** Directory entry
*/

#ifndef ENTRY_H
    #define ENTRY_H

typedef struct entry_s {
    char *name;
    struct entry_s *next;
} entry_t;

#endif
