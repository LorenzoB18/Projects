/*
** EPITECH PROJECT, 2026
** my_hunter
** File description:
** game header
*/

#ifndef GAME_H
    #define GAME_H

    #include <CSFML/Graphics.h>
    #include <CSFML/Window.h>
    #include <CSFML/System.h>
    #include <CSFML/Audio.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <time.h>

sfRenderWindow *create_window(void);

sfSprite *create_sprite(const char *path, sfTexture **texture);

void center_button(sfSprite *sprite, sfTexture *texture);

void resize_background(sfSprite *sprite, sfTexture *texture);

int init_game(sfRenderWindow **window, sfSprite **sprites,
    sfTexture **textures, sfClock **clock);

void display_game(sfRenderWindow *window, sfSprite **sprites,
    int game_started);

void display_hud(sfRenderWindow *window, int score,
    int time_left, int best_score);

void display_frame(sfRenderWindow *window);

void display_score(sfRenderWindow *window, int score);

void display_time(sfRenderWindow *window, int time_left);

void display_best(sfRenderWindow *window, int best);

void destroy_game(sfRenderWindow *window, sfSprite **sprites,
    sfTexture **textures, sfClock *clock);

int run_game(void);

int analyse_events(sfRenderWindow *window, sfEvent *event,
    sfSprite **sprites, int game_started);

void update_soldier(sfSprite *soldier, sfClock *clock,
    float *timer, int *frame);

void random_position(sfSprite *soldier);

void game_loop(sfRenderWindow *window, sfSprite **sprites,
    sfClock *clock, sfSound *sound);

void update_timer_clock(sfClock *timer_clock,
    int *game_started, float *time_left);

void reset_round(int *game_started, int *score,
    float *time_left, float *timer);

void reset_target(sfSprite *soldier, sfClock *clock,
    float *timer, int *frame);

void update_target(sfSprite *soldier, sfClock *clock,
    float *timer, int *frame);

#endif
