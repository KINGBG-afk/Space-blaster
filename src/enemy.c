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

const char *gorge_model[] = {
    "/MM\\",
    "|~~|"};

const char **get_enemy_model(EnemyType type)
{
    switch (type)
    {
    case STEVE:
        return steve_model;
    case ROBERT:
        return robert_model;
    case GORGE:
        return gorge_model;

    // good luck getting the default case
    default:
        return NULL;
    }
}
int get_enemy_width(EnemyType type)
{
    // question? should we just make it return 4 instead of a switch case?
    switch (type)
    {
    case STEVE:
        return 4;
    case ROBERT:
        return 4;
    case GORGE:
        return 4;

    default:
        return -1;
    };
}

int get_enemy_height(EnemyType type)
{
    switch (type)
    {
    case STEVE:
        return 2;
    case ROBERT:
        return 2;
    case GORGE:
        return 2;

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
            enemies[i].shoot_cooldown = 2.0 + (rand() / ((double)RAND_MAX + 1.0)) * 1.5;
            enemies[i].last_shot = get_time() - (rand() % 300) / 100.0;

            switch (type)
            {
                // TODO when waves are added health needs to be calculated with a formula perhaps
                // bc on later waves the plaver will be stronger
            case STEVE:
                enemies[i].health = 5;
                enemies[i].bullet_type = NORMAL;
                break;

            case ROBERT:
                enemies[i].health = 7;
                enemies[i].bullet_type = EXPLODING;
                break;
            case GORGE:
                enemies[i].health = 10;
                enemies[i].bullet_type = ROCKET;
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

        switch (enemy->enemy_type)
        {
        case STEVE:
            coins++;
            return 1;
        case ROBERT:
            coins += 2;
            return 2;
        case GORGE:
            coins += 3;
            return 3;

        default:
            break;
        }
    }
    return 0;
}

EnemyType get_random_enemy(void)
{
    // this way steve is more likely to spawn than gorge
    int random = rand() % 100;

    if (random < 60)
        return STEVE;

    if (random < 90)
        return ROBERT;

    return GORGE;
}

int count_enemies_alive(void)
{
    int count = 0;

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (enemies[i].alive)
            count++;
    }
    return count;
}