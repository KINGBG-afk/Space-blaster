#include "player.h"

// #ifndef - meaning if GAME_H is not defined
#ifndef GAME_H
#define GAME_H

#define FPS 20

void start_game(void);
void draw_main_screen();
void run();
void run(void);
void draw_upgrade_screen();
void pause_menu();
void clear_screen_array(void);
void clear_stats_array(void);
void draw_stats(int x, int y, char *s);
void draw_player(Player *player);
void draw_enemies(void);
void draw_bullets(void);
void draw_pause_screen(void);
void draw_upgrade_screen(void);
void draw_main_screen(void);
void render_game_screen(void);
void render_stats_screen(void);
void exit_game(void);

#endif