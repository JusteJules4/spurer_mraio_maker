#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "../include/colors.h"
#include "../include/game.h"
#include "../include/my.h"

static void key_pressed_handler(game_t *game, sfEvent *event)
{
    if (event->key.code == sfKeyC) {
        game->window.cursor = !game->window.cursor;
        sfRenderWindow_setMouseCursorVisible(
            game->window.render_window, game->window.cursor);
    }
    if (event->key.code == sfKeyH)
        game->debug.display_hitboxes = !game->debug.display_hitboxes;
    if (event->key.code == sfKeyT)
        game->debug.display_tiles = !game->debug.display_tiles;
    if (event->key.code == sfKeyB)
        game->debug.display_background = !game->debug.display_background;
    if (event->key.code == sfKeyLeft) {
        if (game->selected_tile.type - 1 == -1)
            game->selected_tile.type = TILE_COUNT;
        else
            game->selected_tile.type = (game->selected_tile.type - 1) % (TILE_COUNT + 1);
    }
    if (event->key.code == sfKeyRight)
        game->selected_tile.type = (game->selected_tile.type + 1) % (TILE_COUNT + 1);
    if (event->key.code == sfKeyEscape)
        close_game(game);
}

static void events_handler(game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(game->window.render_window, &event)) {
        if (event.type == sfEvtKeyPressed)
            key_pressed_handler(game, &event);
        if (event.type == sfEvtMouseButtonPressed)
            if (!tile_already_there(game) && game->selected_tile.type != TILE_COUNT)
                put_tile_on_map(game);
        if (event.type == sfEvtClosed)
            close_game(game);
    }
}

int usage(int ac, char *arg)
{
    FILE *stream = stdout;

    if (ac > 2 || strcmp(arg, "-h") != 0)
        stream = stderr;
    fprintf(stream, BHRED "\nSpurer Mraio Maker" RESET 
        " - " ITAL "Utility for making levels in Spurer Mraio Bros.\n\n" RESET);
    fprintf(stream, UNDL "User interactions:\n" RESET);
    fprintf(stream, "     " YELB "[C]" RESET "\t\ttoggle cursor\n");
    fprintf(stream, BLUB "[Z]" RESET " " BLUB "[Q]" RESET " "
        BLUB "[S]" RESET " " BLUB "[D]" RESET "\t\tmove camera\n");
    fprintf(stream, "   " MAGB "[LSHIFT]" RESET "\t\tmove faster\n");
    fprintf(stream, REDB "[LEFT]" RESET " " REDB "[RIGHT]" RESET "\t\tchange selected tile\n\n");
    if (stream == stderr)
        return (84);
    else
        return (0);
}

void game_handler(game_t *game)
{
    if (game->debug.display_background)
        sfRenderWindow_drawSprite(game->window.render_window,
            game->background.sprite, NULL);
    if (game->debug.display_tiles)
        for (int i = 0; i < game->tile_count; i++)
            if (!game->tiles[i].invisible)
                sfRenderWindow_drawSprite(game->window.render_window,
                    game->tiles[i].sprite, NULL);
}

void move_hitbox_cursor(game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(game->window.render_window);
    sfVector2f pos = sfRenderWindow_mapPixelToCoords(game->window.render_window,
        mouse_pos, game->window.view);
    float snapped_x = floorf(pos.x / 59.2) * 59.2;
    float snapped_y = floorf(pos.y / 59.2) * 59.2;

    sfRectangleShape_setPosition(game->cursor_hitbox, (sfVector2f){snapped_x, snapped_y});
}

int main(int ac, char **av)
{
    game_t game = {0};

    if (ac > 1)
        return (usage(ac, av[1]));
    srand(time(NULL));
    // count_tiles(&game);
    init_game(&game);
    // level_parsing(&game);
    while (sfRenderWindow_isOpen(game.window.render_window)) {
        sfRenderWindow_clear(game.window.render_window, sfColor_fromRGB(92, 148, 252));
        game_handler(&game);
        view_handler(&game);
        move_hitbox_cursor(&game);
        tiles_handler(&game);
        if (game.debug.display_hitboxes)
            sfRenderWindow_drawRectangleShape(game.window.render_window, game.cursor_hitbox, NULL);
	    sfRenderWindow_display(game.window.render_window);
        events_handler(&game);
    }
    sfRenderWindow_destroy(game.window.render_window);
    return (0);
}