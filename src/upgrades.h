#ifndef UPGRADES_H
#define UPGRADES_H

#define FIRE_INTERVAL 1.40
#define FIRE_INTERVAL_MIN 0.25
#define FIRE_UPGRADE_FACTOR 0.8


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
    DOUBLE_DAMAGE

} UpgradeID;

void upgrade_fire_rate(double *fire_interval);
#endif


typedef struct node
{
    int number;
    struct node *node;
} node;