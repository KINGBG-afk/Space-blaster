#include "upgrades.h"
#include "player.h"
#include <stdlib.h>
#include "timer.h"

int coins = 0;
double double_damage_expires = 0.0;

// sheild value - damage it can take and its min value is its max value
// fire rate value - seconds till next shot
// heal value - how many hearts you heal
// double damage value - how many seconds its active
Upgrade upgrades[UPGRADE_COUNT] = {
    // ID             tyoe      level   factor   value  min_value   active   cost
    {SHIELD,          TIMED,      1,      2,      10,       20,       0,    5},
    {FIRE_RATE,       PERNAMENT,  1,      0.8,    1.30,     0.25,     1,    5},
    {HEAL,            PERNAMENT,  1,      2,      1,        5,        1,    5},
    {DOUBLE_DAMAGE,   TIMED,      1,      2,      3,        10,       0,    5}};

void reset_upgrades(Upgrade *upgrades)
{
    for (int i = 0; i < UPGRADE_COUNT; i++)
    {
        upgrades[i].level = 1;
        if (upgrades[i].type == TIMED)
        {
            upgrades[i].active = 0;

            switch (upgrades[i].id)
            {
            case SHIELD:
                upgrades[i].value = 10;
                break;

            case DOUBLE_DAMAGE:
                upgrades[i].value = 1;
                break;

            default:
                break;
            }
        }
    }
}

Upgrade *get_upgrade(UpgradeID id)
{
    if (id < 0 || id >= UPGRADE_COUNT)
        return NULL;

    return &upgrades[id];
}

int get_upgrade_price(UpgradeID id)
{
    return upgrades[id].init_cost * upgrades[id].level;
}

void upgrade_fire_rate(void)
{
    Upgrade *fire_rate = get_upgrade(FIRE_RATE);
    if (fire_rate->value > fire_rate->min_value)
    {
        fire_rate->value *= fire_rate->upgrade_factor;
        fire_rate->level++;

        if (fire_rate->value < fire_rate->min_value)
        {
            fire_rate->level--;
            fire_rate->value = fire_rate->min_value;
        }
    }
}

void upgrade_sheild(void)
{
    Upgrade *sheild = get_upgrade(SHIELD);
    // not my proudest work but min_value is actually its max_value
    // yeah no very well thought
    if (sheild->value < sheild->min_value)
    {
        sheild->value *= sheild->upgrade_factor;
        sheild->level++;

        if (sheild->value > sheild->min_value)
        {
            sheild->level--;
            sheild->value = sheild->min_value;
        }
    }
}

void upgrade_heal(void)
{
    Upgrade *heal = get_upgrade(HEAL);
    if (heal->value < heal->min_value)
    {
        heal->value *= heal->upgrade_factor;
        heal->level++;

        if (heal->value > heal->min_value)
        {
            heal->level--;
            heal->value = heal->min_value;
        }
    }
}

void upgrade_double_damage(void)
{
    Upgrade *double_damage = get_upgrade(DOUBLE_DAMAGE);
    if (double_damage->value < double_damage->min_value)
    {
        double_damage->value *= double_damage->upgrade_factor;
        double_damage->level++;

        if (double_damage->value > double_damage->min_value)
        {
            double_damage->level--;
            double_damage->value = double_damage->min_value;
        }
    }
}

void apply_heal(Player *player)
{
    if (upgrades[HEAL].value + player->health > 5)
    {
        player->health = 5;
    }
    else
        player->health += upgrades[HEAL].value;
}

void activate_shield(void)
{
    get_upgrade(SHIELD)->active = 1;
}

void damage_shield(int damage)
{
    Upgrade *u = get_upgrade(SHIELD);

    if (!u->active)
        return;

    u->value -= damage;

    if (u->value <= 0)
    {
        u->value = 0;
        u->active = 0;
    }
}

void activate_double_damage(void)
{

    Upgrade *u = get_upgrade(DOUBLE_DAMAGE);

    double now = get_time();

    if (u->active && double_damage_expires > now)
    {
        double_damage_expires += u->value;

        double max_expiry = now + u->min_value;

        if (double_damage_expires > max_expiry)
        {
            double_damage_expires = max_expiry;
        }
    }
    else
    {
        u->active = 1;
        double_damage_expires = now + u->value;
    }
}

void update_double_damage()
{
    Upgrade *damage = get_upgrade(DOUBLE_DAMAGE);

    if (damage->active && get_time() >= double_damage_expires)
    {
        damage->active = 0;
        double_damage_expires = 0.0;
    }
}