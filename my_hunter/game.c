/*
** EPITECH PROJECT, 2026
** my_hunter
** File description:
** game
*/

#include "game.h"

static int process_events(sfRenderWindow *window,
    sfSprite **sprites, int *game_started)
{
    sfEvent event;
    int hits = 0;
    int action = 0;

    while (sfRenderWindow_pollEvent(window, &event)) {
        action = analyse_events(window, &event, sprites, *game_started);
        if (action == 1)
            *game_started = 1;
        if (action == 2)
            hits++;
        if (action == 3)
            sfRenderWindow_close(window);
    }
    return hits;
}

static void handle_hits(sfSound *sound, int *score,
    int hits, sfSprite *soldier)
{
    while (hits > 0) {
        sfSound_play(sound);
        (*score)++;
        random_position(soldier);
        hits--;
    }
}

static void update_best(int score, int *best_score)
{
    if (score > *best_score)
        *best_score = score;
}

static void update_state(sfSprite **sprites, sfClock **clocks,
    int *state, float *times)
{
    update_timer_clock(clocks[1], &state[0], &times[1]);
    if (state[0] == 1 && times[1] <= 0) {
        reset_round(&state[0], &state[1], &times[1], &times[0]);
        reset_target(sprites[2], clocks[0], &times[0], &state[3]);
    }
    if (state[0] == 1)
        update_target(sprites[2], clocks[0], &times[0], &state[3]);
}

static void render_frame(sfRenderWindow *window,
    sfSprite **sprites, int *state, float *times)
{
    display_game(window, sprites, state[0]);
    display_hud(window, state[1], (int)times[1], state[2]);
    display_frame(window);
}

void game_loop(sfRenderWindow *window, sfSprite **sprites,
    sfClock *clock, sfSound *sound)
{
    int state[4] = {0, 0, 0, 0};
    int hits = 0;
    float times[2] = {0.0f, 30.0f};
    sfClock *clocks[2];

    clocks[0] = clock;
    clocks[1] = sfClock_create();
    while (sfRenderWindow_isOpen(window)) {
        hits = process_events(window, sprites, &state[0]);
        handle_hits(sound, &state[1], hits, sprites[2]);
        update_best(state[1], &state[2]);
        update_state(sprites, clocks, state, times);
        render_frame(window, sprites, state, times);
    }
    sfClock_destroy(clocks[1]);
}
