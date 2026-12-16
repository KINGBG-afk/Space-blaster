#include <stdlib.h>
#include "drop.h"
#include "player.h"
#include "utils.h"

Drop drops[MAX_DROPS];

void spawn_drop(int x, int y)
{
    // if (rand() % 100 >= DROP_CHANCE)
    //     return;

    for (int i = 0; i < MAX_DROPS; i++)
    {
        if (!drops[i].alive)
        {
            drops[i].x = x;
            drops[i].y = y;
            drops[i].alive = 1;

            int roll = rand() % 100;

            if (roll < 35)
                drops[i].upgrade_id = HEAL;
            else if (roll < 70)
                drops[i].upgrade_id = DOUBLE_DAMAGE;
            else
                drops[i].upgrade_id = SHEILD;

            break;
        }
    }
}

void update_drops(Player *player)
{
    for (int i = 0; i < MAX_DROPS; i++)
    {
        // Drop *drop = &drop[i];

        if (!drops[i].alive)
            continue;

        drops[i].y++;

        if (drops[i].y >= MIN_ROWS - 1)
        {
            drops[i].alive = 0;
            continue;
        }
        // check player collision
        if (drops[i].x >= player->x &&
            drops[i].x < player->x + PLAYER_WIDTH &&
            drops[i].y >= player->y &&
            drops[i].y < player->y + PLAYER_HEIGHT)
        {
            switch (drops[i].upgrade_id)
            {
            case SHEILD:
                upgrades[SHEILD].active = 1;
                break;

            case HEAL:
                apply_heal(player);
                break;

            case DOUBLE_DAMAGE:
                upgrades[DOUBLE_DAMAGE].active = 1;
                break;

            default:
                break;
            }

            drops[i].alive = 0;
        }
    }
}
