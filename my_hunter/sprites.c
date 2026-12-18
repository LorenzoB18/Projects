/*
** EPITECH PROJECT, 2026
** my_hunter
** File description:
** sprites
*/

#include "game.h"

sfSprite *create_sprite(const char *path, sfTexture **texture)
{
    *texture = sfTexture_createFromFile(path, NULL);
    if (*texture == NULL)
        return NULL;
    return sfSprite_create(*texture);
}

void center_button(sfSprite *sprite, sfTexture *texture)
{
    sfVector2u size = sfTexture_getSize(texture);
    sfVector2f scale = {1.1f, 1.1f};
    sfVector2f position;

    position.x = (1920 - size.x * 1.1f) / 2;
    position.y = (1080 - size.y * 1.1f) / 2;
    sfSprite_setScale(sprite, scale);
    sfSprite_setPosition(sprite, position);
}

void resize_background(sfSprite *sprite, sfTexture *texture)
{
    sfVector2u size = sfTexture_getSize(texture);
    sfVector2f scale;

    scale.x = (float)1920 / size.x;
    scale.y = (float)1080 / size.y;
    sfSprite_setScale(sprite, scale);
}
