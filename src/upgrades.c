#include "upgrades.h"

int coins = 0;

Upgrade upgrades[UPGRADE_COUNT] = {
    // ID             tyoe      level   factor   value      cost
    {SHEILD,          TIMED,       1,    1.3,     100,       5},
    {FIRE_RATE,       PERNAMENT,   1,    0.8,     1.40,      5},
    {HEAL,            PERNAMENT,   1,    1,       1,         5},
    {DOUBLE_DAMAGE,   TIMED,       1,    2,       1,         5}
};


int fire_rate_level = 1;

void upgrade_fire_rate(double *fire_interval)
{
    if (*fire_interval > FIRE_INTERVAL_MIN)
    {
        *fire_interval *= FIRE_UPGRADE_FACTOR;

        if (*fire_interval < FIRE_INTERVAL_MIN)
        {
            *fire_interval = FIRE_INTERVAL_MIN;
        }
    }
}

int buy_fire_rate(double *fire_interval, int *_coins)
{
    if (*_coins >= 5 * fire_rate_level)
    {
        *_coins -= 5 * fire_rate_level;
        upgrade_fire_rate(fire_interval);
        return 1;
    }

    return 1;
}