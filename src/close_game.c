#include "../include/game.h"

void close_game(game_t *game)
{
    for (int i = 0; i < game->tile_count; i++)
        sfSprite_destroy(game->tiles[i].sprite);
    sfTexture_destroy(game->tileset);
    sfSprite_destroy(game->background.sprite);
    sfTexture_destroy(game->background.texture);
    sfView_destroy(game->window.view);
    sfRenderWindow_close(game->window.render_window);
}