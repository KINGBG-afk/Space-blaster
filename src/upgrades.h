#ifndef UPGRADES_H

#include "player.h"

#define UPGRADES_H

extern int coins;
extern double double_damage_expires;

typedef enum
{
    TIMED,
    PERNAMENT
} UpgradeType;

typedef enum
{
    SHIELD,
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
    float min_value;
    int active;
    int init_cost;
} Upgrade;

extern Upgrade upgrades[UPGRADE_COUNT];

void reset_upgrades(Upgrade *upgrades);
void activate_shield(void);
void activate_double_damage(void);
void update_double_damage(void);
void damage_shield(int damage);
void upgrade_fire_rate(void);
void upgrade_sheild(void);
void upgrade_heal(void);
void upgrade_double_damage(void);
void apply_heal(Player *player);
Upgrade *get_upgrade(UpgradeID id);
int get_upgrade_price(UpgradeID id);
#endif
