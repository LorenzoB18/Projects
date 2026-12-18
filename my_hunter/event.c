/*
** EPITECH PROJECT, 2026
** my_hunter
** File description:
** event
*/

#include "game.h"

static int is_sprite_clicked(sfRenderWindow *window,
    sfSprite *sprite, sfVector2i *mouse)
{
    sfVector2f world_pos;
    sfFloatRect bounds;

    world_pos = sfRenderWindow_mapPixelToCoords(window, *mouse, NULL);
    bounds = sfSprite_getGlobalBounds(sprite);
    if (world_pos.x < bounds.position.x ||
        world_pos.x > bounds.position.x + bounds.size.x)
        return 0;
    if (world_pos.y < bounds.position.y ||
        world_pos.y > bounds.position.y + bounds.size.y)
        return 0;
    return 1;
}

static int check_start(sfRenderWindow *window,
    sfEvent *event, sfSprite **sprites)
{
    if (is_sprite_clicked(window, sprites[1],
            &event->mouseButton.position))
        return 1;
    return 0;
}

static int check_game(sfRenderWindow *window,
    sfEvent *event, sfSprite **sprites)
{
    if (is_sprite_clicked(window, sprites[3],
            &event->mouseButton.position))
        return 3;
    if (is_sprite_clicked(window, sprites[2],
            &event->mouseButton.position))
        return 2;
    return 0;
}

int analyse_events(sfRenderWindow *window, sfEvent *event,
    sfSprite **sprites, int game_started)
{
    if (event->type == sfEvtClosed) {
        sfRenderWindow_close(window);
        return 0;
    }
    if (event->type != sfEvtMouseButtonPressed)
        return 0;
    if (event->mouseButton.button != sfMouseLeft)
        return 0;
    if (game_started == 0)
        return check_start(window, event, sprites);
    return check_game(window, event, sprites);
}
