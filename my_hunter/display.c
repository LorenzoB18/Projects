/*
** EPITECH PROJECT, 2026
** my_hunter
** File description:
** display
*/

#include "game.h"

static void set_number(char *str, int index, int value)
{
    if (value < 10) {
        str[index] = value + '0';
        str[index + 1] = '\0';
    } else {
        str[index] = value / 10 + '0';
        str[index + 1] = value % 10 + '0';
        str[index + 2] = '\0';
    }
}

static void draw_text(sfRenderWindow *window, char *str,
    sfVector2f *position)
{
    sfFont *font = sfFont_createFromFile("assets/font.ttf");
    sfText *text = sfText_create(font);

    sfText_setString(text, str);
    sfText_setCharacterSize(text, 30);
    sfText_setFillColor(text, sfWhite);
    sfText_setPosition(text, *position);
    sfRenderWindow_drawText(window, text, NULL);
    sfText_destroy(text);
    sfFont_destroy(font);
}

void display_score(sfRenderWindow *window, int score)
{
    char str[20] = "Score: 0";
    sfVector2f position = {1700, 1000};

    set_number(str, 7, score);
    draw_text(window, str, &position);
}

void display_best(sfRenderWindow *window, int best)
{
    char str[20] = "Best: 0";
    sfVector2f position = {1700, 950};

    set_number(str, 6, best);
    draw_text(window, str, &position);
}

void display_time(sfRenderWindow *window, int time_left)
{
    char str[20] = "Time: 30";
    sfVector2f position = {1700, 30};

    set_number(str, 6, time_left);
    draw_text(window, str, &position);
}

void display_hud(sfRenderWindow *window, int score,
    int time_left, int best_score)
{
    display_score(window, score);
    display_time(window, time_left);
    display_best(window, best_score);
}

void display_game(sfRenderWindow *window, sfSprite **sprites,
    int game_started)
{
    sfRenderWindow_clear(window, sfBlack);
    sfRenderWindow_drawSprite(window, sprites[0], NULL);
    if (game_started == 0)
        sfRenderWindow_drawSprite(window, sprites[1], NULL);
    else {
        sfRenderWindow_drawSprite(window, sprites[3], NULL);
        sfRenderWindow_drawSprite(window, sprites[2], NULL);
    }
}
