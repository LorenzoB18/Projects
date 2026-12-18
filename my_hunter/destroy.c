/*
** EPITECH PROJECT, 2026
** my_hunter
** File description:
** destroy
*/

#include "game.h"

static void destroy_sprites(sfSprite **sprites)
{
    int i = 0;

    while (i < 4) {
        if (sprites[i] != NULL)
            sfSprite_destroy(sprites[i]);
        i++;
    }
}

static void destroy_textures(sfTexture **textures)
{
    int i = 0;

    while (i < 4) {
        if (textures[i] != NULL)
            sfTexture_destroy(textures[i]);
        i++;
    }
}

void destroy_game(sfRenderWindow *window, sfSprite **sprites,
    sfTexture **textures, sfClock *clock)
{
    destroy_sprites(sprites);
    destroy_textures(textures);
    if (clock != NULL)
        sfClock_destroy(clock);
    if (window != NULL)
        sfRenderWindow_destroy(window);
}
