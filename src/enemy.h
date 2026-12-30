#include "bullet.h"

#ifndef ENEMY_H
#define ENEMY_H

// 13 enemies per row on 3 rows
#define MAX_ENEMIES 39

typedef enum
{
    STEVE,
    ROBERT,
    GORGE,
} EnemyType;

typedef struct
{
    int x;
    int y;
    int health;
    int alive;
    BulletType bullet_type;
    EnemyType enemy_type;

    double shoot_cooldown;
    double last_shot;
} Enemy;

extern const char *steve_model[];
extern const char *robert_model[];
extern const char *gorge_model[];

extern Enemy enemies[MAX_ENEMIES];

const char **get_enemy_model(EnemyType type);
int get_enemy_width(EnemyType type);
int get_enemy_height(EnemyType type);
int spawn_enemy(int x, int y, EnemyType type);
int damage_enemy(Enemy *enemy, int damage);
EnemyType get_random_enemy(void);
int count_enemies_alive(void);
#endif