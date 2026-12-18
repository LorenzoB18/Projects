/*
** EPITECH PROJECT, 2026
** my_hunter
** File description:
** window
*/

#include "game.h"

sfRenderWindow *create_window(void)
{
    sfVideoMode mode = {{1920, 1080}, 32};

    return sfRenderWindow_create(mode, "My Hunter",
        sfResize | sfClose, sfWindowed, NULL);
}
