#include "player.h"

#ifndef BULLET_H
#define BULLET_H

// max amount of fired bullets on the screen
#define MAX_BULLETS 100

// this enum is added just for readability
typedef enum
{
    PLAYER,
    ENEMY
} BulletOwner;

typedef enum
{
    NORMAL,
    EXPLODING,
    ROCKET
} BulletType;

typedef struct
{
    int x;
    int y;
    int damage;
    int alive; // 0 for not alive and 1 for alive
    BulletOwner owner;
    BulletType type;
} Bullet;

extern Bullet bullets[MAX_BULLETS];
extern const char normal_bullet_model;
extern const char exploding_bullet_model;
extern const char rocket_bullet_model;

char get_bullet_model(BulletType type);
void update_bullets(Player *player, int *score);
int spawn_bullet(BulletOwner owner, int x, int y, BulletType type);

#endif