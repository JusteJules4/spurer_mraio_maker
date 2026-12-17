#include "../include/game.h"

void view_handler(game_t *game)
{
    sfVector2f new_pos = sfView_getCenter(game->window.view);
    bool left = sfKeyboard_isKeyPressed(sfKeyQ);
    bool right = sfKeyboard_isKeyPressed(sfKeyD);
    bool up = sfKeyboard_isKeyPressed(sfKeyZ);
    bool down = sfKeyboard_isKeyPressed(sfKeyS);
    int value = sfKeyboard_isKeyPressed(sfKeyLShift) ? 20 : 10;

    if (left && !right && new_pos.x + game->window.size.x /2 > game->window.size.x)
        new_pos.x -= value;
    if (!left && right)
        new_pos.x += value;
    if (up && !down && new_pos.y - game->window.size.y / 2 > 0)
        new_pos.y -= value;
    if (!up && down && new_pos.y + game->window.size.y / 2 - 165 < game->window.size.y)
        new_pos.y += value;
    sfView_setCenter(game->window.view, new_pos);
    sfRenderWindow_setView(game->window.render_window, game->window.view);
}
