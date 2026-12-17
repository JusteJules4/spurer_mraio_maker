#include <stdio.h>
#include <string.h>
#include "../include/game.h"
#include "../include/my.h"

bool tile_already_there(game_t *game)
{
    for (int i = 0; i < game->tile_count; i++) {
        if ((int)game->tiles[i].pos.x == (int)game->selected_tile.pos.x
            && (int)game->tiles[i].pos.y == (int)game->selected_tile.pos.y)
            return (true);
    }
    return (false);
}

void put_tile_on_map(game_t *game)
{
    FILE *fp = fopen("level_generator/temp.txt", "a");
    char buffer[100];

    if (!fp) {
        fprintf(stderr, "Error while opening temp file.\n");
        exit(84);
    }
    game->selected_tile.collision = 1;
    game->selected_tile.interaction = 0;
    game->selected_tile.deadly = 0;
    game->selected_tile.invisible = 0;
    sprintf(buffer, "%d unnamed_tile %d %d %d %d %d %d\n", game->selected_tile.type,
        (int)(game->selected_tile.pos.x / (16.0f * 3.7f)), (int)(game->selected_tile.pos.y / (16.0f * 3.7f)),
        game->selected_tile.collision, game->selected_tile.interaction, game->selected_tile.deadly,
        game->selected_tile.invisible);
    fwrite(buffer, strlen(buffer), 1, fp);
    fclose(fp);
    if (game->tile_count == 0)
        game->tiles = malloc(sizeof(tile_t));
    else
        game->tiles = realloc(game->tiles, sizeof(tile_t) * (game->tile_count + 1));
    if (game->selected_tile.type == FLAG)
        game->tiles[game->tile_count].sprite = sfSprite_create(game->object_tileset);
    else
        game->tiles[game->tile_count].sprite = sfSprite_create(game->tileset);
    game->tiles[game->tile_count].type = game->selected_tile.type;
    game->tiles[game->tile_count].pos = game->selected_tile.pos;
    game->tiles[game->tile_count].rect.size = (sfVector2i){16, 16};
    game->tiles[game->tile_count].rect.position = get_position_in_tileset(game->tiles[game->tile_count].type, game->biome);
    game->tiles[game->tile_count].collision = game->selected_tile.collision;
    game->tiles[game->tile_count].interaction = game->selected_tile.interaction;
    game->tiles[game->tile_count].deadly = game->selected_tile.deadly;
    game->tiles[game->tile_count].invisible = game->selected_tile.invisible;
    sfSprite_setTextureRect(game->tiles[game->tile_count].sprite, game->tiles[game->tile_count].rect);
    sfSprite_setPosition(game->tiles[game->tile_count].sprite, game->tiles[game->tile_count].pos);
    sfSprite_setScale(game->tiles[game->tile_count].sprite, (sfVector2f){3.7, 3.7});
    game->tile_count++;
}

void tiles_handler(game_t *game)
{
    game->selected_tile.pos = sfRectangleShape_getPosition(game->cursor_hitbox);
    sfSprite_setPosition(game->selected_tile.sprite, game->selected_tile.pos);
    if (game->selected_tile.type != TILE_COUNT) {
        if (game->selected_tile.type == FLAG)
            sfSprite_setTexture(game->selected_tile.sprite, game->object_tileset, false);
        else
            sfSprite_setTexture(game->selected_tile.sprite, game->tileset, false);
        game->selected_tile.rect.position = get_position_in_tileset(game->selected_tile.type, game->biome);
        sfSprite_setTextureRect(game->selected_tile.sprite, game->selected_tile.rect);
        sfRenderWindow_drawSprite(game->window.render_window, game->selected_tile.sprite, NULL);
    }
}
