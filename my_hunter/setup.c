/*
** EPITECH PROJECT, 2026
** my_hunter
** File description:
** setup
*/

#include "game.h"
#include <stdlib.h>
#include <time.h>

static int load_audio(sfMusic **music, sfSoundBuffer **sound_buffer,
    sfSound **sound)
{
    *music = sfMusic_createFromFile("assets/music/musique.mp3");
    *sound_buffer = sfSoundBuffer_createFromFile("assets/music/tir.mp3");
    if (*music == NULL || *sound_buffer == NULL)
        return 0;
    *sound = sfSound_create(*sound_buffer);
    if (*sound == NULL)
        return 0;
    return 1;
}

static void destroy_audio(sfMusic *music,
    sfSoundBuffer *sound_buffer, sfSound *sound)
{
    if (sound != NULL)
        sfSound_destroy(sound);
    if (sound_buffer != NULL)
        sfSoundBuffer_destroy(sound_buffer);
    if (music != NULL)
        sfMusic_destroy(music);
}

static int start_game(sfRenderWindow **window, sfSprite **sprites,
    sfTexture **textures, sfClock **clock)
{
    if (init_game(window, sprites, textures, clock) == 0) {
        destroy_game(*window, sprites, textures, *clock);
        return 0;
    }
    return 1;
}

static int play_game(sfRenderWindow *window,
    sfSprite **sprites, sfClock *clock)
{
    sfMusic *music = NULL;
    sfSoundBuffer *sound_buffer = NULL;
    sfSound *sound = NULL;

    if (load_audio(&music, &sound_buffer, &sound) == 0) {
        destroy_audio(music, sound_buffer, sound);
        return 84;
    }
    sfMusic_setLooping(music, true);
    sfMusic_play(music);
    game_loop(window, sprites, clock, sound);
    destroy_audio(music, sound_buffer, sound);
    return 0;
}

int run_game(void)
{
    sfRenderWindow *window = NULL;
    sfSprite *sprites[4] = {NULL};
    sfTexture *textures[4] = {NULL};
    sfClock *clock = NULL;

    srand(time(NULL));
    if (start_game(&window, sprites, textures, &clock) == 0)
        return 84;
    if (play_game(window, sprites, clock) == 84) {
        destroy_game(window, sprites, textures, clock);
        return 84;
    }
    destroy_game(window, sprites, textures, clock);
    return 0;
}
