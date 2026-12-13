#include "upgrades.h"
#include <stdlib.h>

int coins = 0;

Upgrade upgrades[UPGRADE_COUNT] = {
    // ID             tyoe      level   factor   value  min_value   cost
    {SHEILD,          TIMED,       1,    1.3,     100,   3,          5},
    {FIRE_RATE,       PERNAMENT,   1,    0.8,     1.40,  0.25,       5},
    {HEAL,            PERNAMENT,   1,    1,       1,     1,          5},
    {DOUBLE_DAMAGE,   TIMED,       1,    2,       1,     2,          5}
};


int fire_rate_level = 1;

Upgrade *get_upgrade(UpgradeID id)
{
    if (id < 0 || id >= UPGRADE_COUNT)
    {
        return NULL;
    }

    return &upgrades[id];
}

int get_upgrade_price(UpgradeID id) {
    return upgrades[id].init_cost * upgrades[id].level; 
}

void upgrade_fire_rate()
{
    if (upgrades[FIRE_RATE].value > upgrades[FIRE_RATE].min_value)
    {
        upgrades[FIRE_RATE].value *= upgrades[FIRE_RATE].upgrade_factor;

        if (upgrades[FIRE_RATE].value < upgrades[FIRE_RATE].min_value)
        {
            upgrades[FIRE_RATE].value = upgrades[FIRE_RATE].min_value;
        }
    }
}
