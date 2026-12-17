#include "../include/game.h"

int init_window(window_t *window)
{
    window->size = (sfVector2u){1280, 720};
    window->video_mode = (sfVideoMode){window->size, 32};
    window->render_window = sfRenderWindow_create(window->video_mode,
        "Spurer Mraio Maker", sfDefaultStyle, sfWindowed, NULL);
    if (window->render_window == NULL)
        return (84);
    sfRenderWindow_setFramerateLimit(window->render_window, 60);
    sfRenderWindow_setMouseCursorVisible(window->render_window, true);
    window->cursor = true;
    window->view = sfView_create();
    sfView_setSize(window->view, (sfVector2f){1280, 720});
    sfView_setCenter(window->view, (sfVector2f){window->size.x / 2, window->size.y / 2 + 165});
    sfRenderWindow_setView(window->render_window, window->view);
    return (0);
}

void init_background(background_t *background)
{
    background->texture =
        sfTexture_createFromFile("assets/sprites/background.png", NULL);
    background->sprite = sfSprite_create(background->texture);
    sfSprite_setScale(background->sprite, (sfVector2f){3.7, 3.7});
}

void create_hitbox_cursor(game_t *game)
{
    game->cursor_hitbox = sfRectangleShape_create();
    sfRectangleShape_setPosition(game->cursor_hitbox, (sfVector2f){0, 0});
    sfRectangleShape_setSize(game->cursor_hitbox, (sfVector2f){16.0f * 3.7f, 16.0f * 3.7f});
    sfRectangleShape_setFillColor(game->cursor_hitbox, sfTransparent);
    sfRectangleShape_setOutlineColor(game->cursor_hitbox, sfBlack);
    sfRectangleShape_setOutlineThickness(game->cursor_hitbox, 2);
}

int init_game(game_t *game)
{
    if (init_window(&game->window) == 84)
        return (84);
    init_background(&game->background);
    create_hitbox_cursor(game);
    game->tileset = sfTexture_createFromFile("assets/sprites/tileset.png", NULL);
    game->enemy_tileset = sfTexture_createFromFile("assets/sprites/enemies.png", NULL);
    game->object_tileset = sfTexture_createFromFile("assets/sprites/objects.png", NULL);
    game->tile_count = 0;
    game->biome = OVERWORLD;
    game->world = 1;
    game->level = 1;
    game->debug.display_hitboxes = true;
    game->debug.display_background = true;
    game->debug.display_tiles = true;
    game->selected_tile.sprite = sfSprite_create(game->tileset);
    game->selected_tile.rect = (sfIntRect){{0, 0}, {16, 16}};
    sfSprite_setTextureRect(game->selected_tile.sprite, game->selected_tile.rect);
    sfSprite_setScale(game->selected_tile.sprite, (sfVector2f){3.7, 3.7});
    game->selected_tile.type = TILE_COUNT;
    return (0);
}