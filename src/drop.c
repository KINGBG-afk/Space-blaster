#include <stdlib.h>
#include "drop.h"
#include "player.h"
#include "utils.h"

Drop drops[MAX_DROPS];

void spawn_drop(int x, int y)
{
    // TODO add this when final build is done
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
        Drop *drop = &drops[i];

        if (!drop->alive)
            continue;

        drop->y++;

        if (drop->y >= MIN_ROWS - 1)
        {
            drop->alive = 0;
            continue;
        }
        // check player collision
        if (drop->x >= player->x &&
            drop->x < player->x + PLAYER_WIDTH &&
            drop->y >= player->y &&
            drop->y < player->y + PLAYER_HEIGHT)
        {
            switch (drop->upgrade_id)
            {
            case SHEILD:
                upgrades[SHEILD].active = 1;
                break;

            case HEAL:
                apply_heal(player);
                break;

            case DOUBLE_DAMAGE:
                upgrades[DOUBLE_DAMAGE].active = 1;
                activate_double_damage();
                break;

            default:
                break;
            }

            drop->alive = 0;
        }
    }
}
