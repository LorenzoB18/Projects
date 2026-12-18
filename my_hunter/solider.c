/*
** EPITECH PROJECT, 2026
** my_hunter
** File description:
** solider
*/

#include "game.h"
#include <stdlib.h>

static void animate_soldier(sfSprite *soldier, int *frame)
{
    const sfTexture *texture = sfSprite_getTexture(soldier);
    sfVector2u size = sfTexture_getSize(texture);
    sfIntRect rect;

    rect.position.x = (*frame) * (size.x / 3);
    rect.position.y = 0;
    rect.size.x = size.x / 3;
    rect.size.y = size.y;
    sfSprite_setTextureRect(soldier, rect);
    *frame = (*frame + 1) % 3;
}

void random_position(sfSprite *soldier)
{
    sfFloatRect bounds = sfSprite_getGlobalBounds(soldier);
    int max_x = 1920 - (int)bounds.size.x;
    int max_y = 1080 - (int)bounds.size.y;
    sfVector2f position;

    if (max_x < 1)
        max_x = 1;
    if (max_y < 1)
        max_y = 1;
    position.x = rand() % max_x;
    position.y = rand() % max_y;
    sfSprite_setPosition(soldier, position);
}

static void move_soldier(sfSprite *soldier, float dt)
{
    sfVector2f position = sfSprite_getPosition(soldier);

    position.x += 150.0f * dt;
    if (position.x > 1920)
        random_position(soldier);
    else
        sfSprite_setPosition(soldier, position);
}

void update_soldier(sfSprite *soldier, sfClock *clock,
    float *timer, int *frame)
{
    float dt = sfTime_asSeconds(sfClock_restart(clock));

    if (dt > 0.05f)
        dt = 0.05f;
    *timer += dt;
    if (*timer >= 0.25f) {
        animate_soldier(soldier, frame);
        *timer = 0.0f;
    }
    move_soldier(soldier, dt);
}
