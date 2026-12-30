#include "bullet.h"
#include "utils.h"
#include "player.h"
#include "upgrades.h"
#include "drop.h"
#include "enemy.h"

const char normal_bullet_model = '|';
const char exploding_bullet_model = 'O';
const char rocket_bullet_model = 'V';
Bullet bullets[MAX_BULLETS];

// helper func
static int in_box(int px, int py, int x, int y, int w, int h)
{
    return px >= x && px < x + w && py >= y && py < y + h;
}

char get_bullet_model(BulletType type)
{
    switch (type)
    {
    case NORMAL:
        return normal_bullet_model;
    case EXPLODING:
        return exploding_bullet_model;
    case ROCKET:
        return rocket_bullet_model;

    default:
        return '-';
    }
}

void update_bullets(Player *player, int *score)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *bullet = &bullets[i];

        if (!bullet->alive)
            continue;

        bullet->y += bullet->owner == PLAYER ? -1 : 1;

        // check if outside the visible screen
        if (bullet->y < 1 || bullet->y > MIN_ROWS - 2)
        {
            bullet->alive = 0;
            continue;
        }

        for (int j = 0; j < MAX_ENEMIES; j++)
        {
            if (!enemies[j].alive)
                continue;

            // check if bullet hit something
            if (
                in_box(
                    bullet->x, bullet->y, enemies[j].x, enemies[j].y,
                    get_enemy_width(enemies[j].enemy_type), get_enemy_height(enemies[j].enemy_type)) &&
                bullet->owner == PLAYER)
            {
                int was_alive = enemies[j].alive;

                // score is multiplied by 10
                *score += damage_enemy(
                              &enemies[j],
                              upgrades[DOUBLE_DAMAGE].active
                                  ? bullet->damage * 2
                                  : bullet->damage) *
                          10;

                if (was_alive && !enemies[j].alive)
                    spawn_drop(enemies[j].x + get_enemy_width(enemies[j].enemy_type) / 2, enemies[j].y);
                bullet->alive = 0;
                break;
            }

            // check if sheild upgrade is active and hit
            else if (upgrades[SHIELD].active &&
                     bullet->x >= player->x - 1 &&
                     bullet->x <= player->x + 4 &&
                     bullet->y == player->y - 2 &&
                     bullet->owner == ENEMY)
            {
                damage_shield(bullet->damage);
                bullet->alive = 0;
                break;
            }

            else if (
                in_box(bullet->x, bullet->y, player->x, player->y, PLAYER_WIDTH, PLAYER_HEIGHT) && bullet->owner == ENEMY)
            {
                // hits player
                damage_player(player, bullet->damage);
                bullet->alive = 0;
                break;
            }
        }
    }
}

// NOTE: i mean as of now i dont need that index returned but lets keep it like this
int spawn_bullet(BulletOwner owner, int x, int y, BulletType type)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (!bullets[i].alive)
        {
            bullets[i].alive = 1;
            bullets[i].x = x;
            bullets[i].y = y;
            bullets[i].owner = owner;
            bullets[i].type = type;

            switch (type)
            {
            case NORMAL:
                bullets[i].damage = 1;
                break;
            case EXPLODING:
                bullets[i].damage = 2;
                break;
            case ROCKET:
                bullets[i].damage = 3;
                break;

            default:
                break;
            }

            return i;
        }
    }
    return -1;
}