#include <stdio.h>
#include <stdlib.h>
#include "enemy.h"
#include "timer.h"
#include "upgrades.h"

Enemy enemies[MAX_ENEMIES] = {0};

const char *steve_model[] = {
    "dOOb",
    "^/\\^"};

const char *robert_model[] = {
    "(@@)",
    "/\"\"\\"};

const char **get_enemy_model(EnemyType type)
{
    switch (type)
    {
    case Steve:
        return steve_model;
    case Robert:
        return robert_model;

    // good luck not getting the default case
    default:
        return NULL;
    }
}
int get_enemy_width(EnemyType type)
{
    switch (type)
    {
    case Steve:
        return 4;
    case Robert:
        return 4;
    case Gorge:
        return 12;

    default:
        return -1;
    };
}

int get_enemy_height(EnemyType type)
{
    switch (type)
    {
    case Steve:
        return 2;
    case Robert:
        return 2;
    case Gorge:
        return 12;

    default:
        return -1;
    };
}
int spawn_enemy(int x, int y, EnemyType type)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!enemies[i].alive)
        {
            enemies[i].x = x;
            enemies[i].y = y;
            enemies[i].alive = 1;
            enemies[i].enemy_type = type;
            enemies[i].shoot_cooldown = 2.0;
            enemies[i].last_shot = get_time() - (rand() % 300) / 100.0;

            switch (type)
            {
                // TODO when waves are added health needs to be calculated with a formula perhaps
                // bc on later waves the plaver will be stronger
            case Steve:
                enemies[i].health = 5;
                enemies[i].bullet_type = NORMAL;
                break;

            case Robert:
                enemies[i].health = 7;
                enemies[i].bullet_type = EXPLODING;
                break;

            default:
                break;
            }

            return i;
        }
    }

    return -1;
}

int damage_enemy(Enemy *enemy, int damage)
{
    if (!enemy->alive)
        return 0;

    enemy->health -= damage;

    if (enemy->health <= 0)
    {
        enemy->alive = 0;
        coins++;
        return 1;
    }
    return 0;
}