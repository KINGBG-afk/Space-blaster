
#ifndef GAME_H
#define GAME_H

#include "player.h"
#ifdef __WIN32
#define FPS 30
#else
#define FPS 20
#endif

void start_game(void);
void draw_warning();
void run(void);
void reset_player(Player *player);
int can_pay(int price);
void update_double_damage();
void draw_upgrade_screen();
void pause_menu();
void start_new_wave(void);
void clear_screen_array(void);
void clear_stats_array(void);
void draw_stats(int x, int y, char *s);
void draw_player(Player *player);
void draw_enemies(void);
void draw_bullets(void);
void draw_game_screen(void);
void draw_stats_screen(void);
void draw_sheild(Player *player);
void draw_drops(void);
void exit_game(void);

#endif