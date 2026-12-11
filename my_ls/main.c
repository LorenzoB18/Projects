/*
** EPITECH PROJECT, 2026
** my_ls
** File description:
** Main
*/

#include "my_ls.h"

int main(int argc, char **argv)
{
    options_t options = {0, 0, 0, 0, 0, 0};

    if (parse_options(argc, argv, &options) == 84)
        return 84;
    return list_directory(&options);
}
