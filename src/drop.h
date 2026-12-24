#ifndef DROP_H
#define DROP_H

#include "upgrades.h"
#include "player.h"


#define MAX_DROPS 30
#define DROP_CHANCE 12

typedef struct
{
    int x, y;
    int alive;
    UpgradeID upgrade_id;
} Drop;

extern Drop drops[MAX_DROPS];

void spawn_drop(int x, int y);
void update_drops(Player *player);

#endif