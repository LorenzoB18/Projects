/*
** EPITECH PROJECT, 2026
** my_hunter
** File description:
** init
*/

#include "game.h"

static int load_assets(sfSprite **sprites, sfTexture **textures)
{
    sprites[0] = create_sprite("assets/mer.png", &textures[0]);
    sprites[1] = create_sprite("assets/start.png", &textures[1]);
    sprites[2] = create_sprite("assets/oiseau.png", &textures[2]);
    sprites[3] = create_sprite("assets/exit.png", &textures[3]);
    if (sprites[0] == NULL || sprites[1] == NULL ||
        sprites[2] == NULL || sprites[3] == NULL)
        return 0;
    return 1;
}

static void setup_sprites(sfSprite **sprites, sfTexture **textures)
{
    sfVector2f scale = {0.5f, 0.5f};
    sfVector2u size = sfTexture_getSize(textures[2]);
    sfIntRect rect;

    resize_background(sprites[0], textures[0]);
    center_button(sprites[1], textures[1]);
    rect.position.x = 0;
    rect.position.y = 0;
    rect.size.x = size.x / 3;
    rect.size.y = size.y;
    sfSprite_setTextureRect(sprites[2], rect);
    sfSprite_setScale(sprites[2], scale);
    sfSprite_setPosition(sprites[2], (sfVector2f){200.0f, 300.0f});
}

int init_game(sfRenderWindow **window, sfSprite **sprites,
    sfTexture **textures, sfClock **clock)
{
    int i = 0;

    while (i < 4) {
        sprites[i] = NULL;
        textures[i] = NULL;
        i++;
    }
    *window = create_window();
    if (*window == NULL)
        return 0;
    if (load_assets(sprites, textures) == 0)
        return 0;
    setup_sprites(sprites, textures);
    *clock = sfClock_create();
    if (*clock == NULL)
        return 0;
    return 1;
}
