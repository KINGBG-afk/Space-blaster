#ifndef SAVE_H
#define SAVE_H

#include <stddef.h>

#define SAVE_FILE "save.dat"

#define MAX_SAVE_SLOTS 3

typedef struct
{
    int coins;
    int score;
    int upgrade_levels[4];
    int wave;
} SaveData;

// this is just to show the user whaat each slot has
extern SaveData slot_data[MAX_SAVE_SLOTS];
extern int slot_available[MAX_SAVE_SLOTS];
extern char slot_text[MAX_SAVE_SLOTS][128];

int save_game_state(SaveData *data, int slot);
int load_game_state(SaveData *data, int slot);
int get_save_path(char *buffer, size_t size, int slot);
int save_exists(int slot);
void save_current_state(int slot, int coins, int score, int wave);

#endif