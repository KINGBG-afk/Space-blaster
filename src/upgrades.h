#ifndef UPGRADES_H
#define UPGRADES_H

#define FIRE_INTERVAL 1.40
#define FIRE_INTERVAL_MIN 0.25
#define FIRE_UPGRADE_FACTOR 0.8

extern int coins;

typedef enum
{
    TIMED,
    PERNAMENT
} UpgradeType;

typedef enum
{
    SHEILD,
    FIRE_RATE,
    HEAL,
    DOUBLE_DAMAGE,
    UPGRADE_COUNT
    // since these are numbers if UPGRADE_COUNT stays at the bottom
    //  we will now how many upgrades there are (i'm lazy to count them)

} UpgradeID;

typedef struct
{
    UpgradeID id;
    UpgradeType type;
    int level;
    float upgrade_factor;
    float value;
    int init_cost;
} Upgrade;

extern Upgrade upgrades[UPGRADE_COUNT];


void upgrade_fire_rate(double *fire_interval);
#endif
