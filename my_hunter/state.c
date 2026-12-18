/*
** EPITECH PROJECT, 2026
** my_hunter
** File description:
** state
*/

#include "game.h"

static float get_elapsed(sfClock *clock)
{
    return sfTime_asSeconds(sfClock_restart(clock));
}

void update_timer_clock(sfClock *timer_clock,
    int *game_started, float *time_left)
{
    if (*game_started == 0) {
        sfClock_restart(timer_clock);
        return;
    }
    *time_left -= get_elapsed(timer_clock);
}

void reset_round(int *game_started, int *score,
    float *time_left, float *timer)
{
    *game_started = 0;
    *score = 0;
    *time_left = 30.0f;
    *timer = 0.0f;
}

void reset_target(sfSprite *soldier, sfClock *clock,
    float *timer, int *frame)
{
    random_position(soldier);
    sfClock_restart(clock);
    *timer = 0.0f;
    *frame = 0;
}

void update_target(sfSprite *soldier, sfClock *clock,
    float *timer, int *frame)
{
    update_soldier(soldier, clock, timer, frame);
}
