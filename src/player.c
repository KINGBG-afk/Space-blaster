#include "player.h"
#include "utils.h"

const char *player_model[PLAYER_HEIGHT] = {
    " /^\\ ",
    "/W|W\\"};

void move_player_left(Player *player)
{
    if (player->x > 1)
        player->x--;
}

void move_player_right(Player *player)
{
    // its -1 for the border and its the same is the move_player_left
    if (player->x < MIN_COLS - PLAYER_WIDTH - 1)
        player->x++;
}

void damage_player(Player *player, int damage)
{
    player->health -= damage;
}
