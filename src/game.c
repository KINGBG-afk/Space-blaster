#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "utils.h"
#include "input.h"
#include "timer.h"
#include "bullet.h"
#include "enemy.h"
#include "upgrades.h"
#include "colors.h"

// apperently if its called 'pause'
// the program gives a segmentation fault for some reason
int paused = 0;

int upgrade = 0;

int running = 0;
int score = 0;

// this is what the player will see
// MIN_ROWS + 1 is for the border - same for MIN_COLS but we also add a null character
char game_screen[MIN_ROWS + 1][MIN_COLS + 2];
char stats_screen[STATS_ROWS + 1][MIN_COLS + 1];

void start_game(void)
{
    draw_main_screen();

    // NOTE add this when game is done

    // TODO handle big characters

    char ch = 'a';
    while (ch != 'e')
    {
        ch = get_char();
        if (ch == 'q')
        {
            exit_game();
            return;
        }
    }

    run();
}

void run()
{
    running = 1;

    // needed for random behaiviorq
    srand(time(NULL));

    double fire_interval = FIRE_INTERVAL;
    double fire_timer = fire_interval;

    // used to write player statistics
    char score_buffer[14] = {0};
    char health_buffer[128] = {0};
    char coins_buffer[10] = {0};

    Player player = {
        .x = 10,
        .y = MIN_ROWS - PLAYER_HEIGHT - 1, // move to the bottom of the screen
        .health = 5,
        .damage = 1,
    };

    // bullets update 30 times a second so we need to limit it
    int control_bullet_update = 0;

    for (int i = 0; i < 7; i++)
    {
        spawn_enemy((6 * i) + 1, 10, Robert);
    }

    input_init();
    clear_screen();
    while (running)
    {
        update_terminal_size();
        // pause the game untill it becomes the needed size
        if (!terminal_size_ok())
        {
            clear_screen();
            printf("Game needs to be at least %u columns and %u rows big\n", MIN_COLS, MIN_ROWS);
            printf("Make the window bigger!\n");

            // lets not waste extra resorces with that
            limit_fps(1);
            continue;
        }

        if (paused == 1)
        {
            clear_screen();
            draw_pause_screen();

            while (paused && running)
            {
                char ch = get_char();

                if (ch == 'e')
                {
                    paused = 0;
                }

                else if (ch == 'u')
                {
                    paused = 0;
                    upgrade = 1;
                }
                else if (ch == 'q')
                {
                    running = 0;
                }
            }

            continue;
        }

        if (upgrade == 1)
        {
            draw_upgrade_screen();
            while (upgrade && running)
            {
                char ch = get_char();

                if (ch == 'e')
                {
                    upgrade = 0;
                }

                else if (ch == 'p')
                {
                    upgrade = 0;
                    paused = 1;
                }
                else if (ch == 'q')
                {
                    running = 0;
                }
            }

            continue;
        }
        int key = input_poll();

        // handle keys
        if (key != -1)
        {
            switch (key)
            {
            case 'a':
                move_player_left(&player);
                break;
            case 'd':
                move_player_right(&player);
                break;

            // game cannot be paused and accessing the upgrade menu at the same time
            case 'p':
                if (upgrade)
                    continue;
                paused = paused ? 0 : 1;
                break;
            case 'u':
                if (paused)
                    continue;
                upgrade = upgrade ? 0 : 1;
                break;
            case 'q':
                running = 0;
                break;
            }
        }

        // build player statistics
        snprintf(score_buffer, sizeof(score_buffer), "Score: %d", score);
        snprintf(coins_buffer, sizeof(coins_buffer), "Coins: %d", coins);

        // if not added old hearths may remain
        health_buffer[0] = '\0';

        int pos = 0;
        for (int i = 0; i < player.health; i++)
        {
            pos += snprintf(
                health_buffer + pos,
                sizeof(health_buffer) - pos,
                RED "♥ " RESET);
        }
        // used for debug pourpeses only when rendering
        // clear_screen();

        // render
        clear_screen_array();
        draw_player(&player);
        draw_enemies();
        draw_bullets();
        render_game_screen();

        clear_stats_array();
        draw_stats(1, 0, score_buffer);
        draw_stats(2, 0, coins_buffer);
        render_stats_screen();

        // HACK: what im doing is not recomended at all
        // please do not take the following 2 lines of code as insparation
        printf("\033[%d;%dH", MIN_ROWS + 1, (term_cols / 2) + 25);
        printf(RED "%s" RESET, health_buffer);

        fflush(stdout);

        // update game elements
        // bullets
        if (!control_bullet_update)
        {
            update_bullets(&player, &score);
            control_bullet_update = 2;
        }
        else
            control_bullet_update--;

        // player
        fire_timer += 1.0 / FPS;
        if (fire_timer >= fire_interval)
        {
            spawn_bullet(PLAYER, player.x + 2, player.y - 1, NORMAL);
            fire_timer -= fire_interval;
        }

        // enemies
        for (int i = 0; i < MAX_ENEMIES; i++)
        {
            if (!enemies[i].alive)
                continue;

            double now = get_time();

            if (now - enemies[i].last_shot >= enemies[i].shoot_cooldown)
            {
                spawn_bullet(
                    ENEMY,
                    enemies[i].x + 2,
                    enemies[i].y + 2,
                    enemies[i].bullet_type);
                enemies[i].last_shot = now;
            }
        }
        limit_fps(FPS);
    }
    exit_game();
}

void clear_screen_array(void)
{
    for (int y = 0; y < MIN_ROWS; y++)
    {
        memset(game_screen[y], '.', MIN_COLS);
        for (int x = 0; x < MIN_COLS; x++)
        {
            // Top and bottom borders
            if (y == MIN_ROWS - 1 || y == 0)
                game_screen[y][x] = '|';

            // Left and right borders
            if (x == MIN_COLS - 1 || x == 0)
                game_screen[y][x] = '|';
        }
        game_screen[y][MIN_COLS] = '\0';
    }
}

void clear_stats_array(void)
{
    for (int y = 0; y < STATS_ROWS; y++)
    {
        memset(stats_screen[y], ' ', MIN_COLS);

        for (int x = 0; x < MIN_COLS; x++)
        {
            // Top and bottom borders
            if (y == STATS_ROWS - 1)
                stats_screen[y][x] = '|';

            // Left and right borders
            if (x == MIN_COLS - 1 || x == 0)
                stats_screen[y][x] = '|';
        }
        stats_screen[y][MIN_COLS] = '\0';
    }
}

void draw_stats(int x, int y, char *s)
{
    if (y < 0 || y >= STATS_ROWS)
        return;

    for (int i = 0; s[i] != '\0' && x + i < MIN_COLS - 1; i++)
    {
        if (x + i >= 1)
            stats_screen[y][x + i] = s[i];
    }
}

// insert the player model into the array
void draw_player(Player *player)
{
    for (int y = 0; y < PLAYER_HEIGHT; y++)
    {
        for (int x = 0; x < PLAYER_WIDTH; x++)
        {
            char c = player_model[y][x];
            if (c != ' ')
            {
                game_screen[player->y + y][player->x + x] = c;
            }
        }
    }
}

// enemies_array just so they dont overlap
void draw_enemies(void)
{
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        if (!enemies[i].alive)
            continue;

        const char **model = get_enemy_model(enemies[i].enemy_type);
        int height = get_enemy_height(enemies[i].enemy_type);
        int width = get_enemy_width(enemies[i].enemy_type);

        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                int screen_x = enemies[i].x + x;
                int screen_y = enemies[i].y + y;

                if (screen_x >= 0 && screen_x < MIN_COLS &&
                    screen_y >= 0 && screen_y < MIN_ROWS)
                {
                    game_screen[screen_y][screen_x] = model[y][x];
                }
            }
        }
    }
}

void draw_bullets()
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        if (!bullets[i].alive)
            continue;

        // check if position is valid
        if (bullets[i].x < 0 || bullets[i].x >= MIN_COLS ||
            bullets[i].y < 0 || bullets[i].y >= MIN_ROWS)
            continue;

        game_screen[bullets[i].y][bullets[i].x] = get_bullet_model(bullets[i].type);
    }
}

void render_game_screen(void)
{
    // moves cursor to the top of the console ready to print the game state
    printf("\033[H");

    for (int y = 0; y < MIN_ROWS; y++)
    {
        center_text(game_screen[y], term_cols);
    }
}

void render_stats_screen(void)
{
    for (int y = 0; y < STATS_ROWS; y++)
    {
        center_text(stats_screen[y], term_cols);
    }
}

// these are the bottom to not obstruct my view
void draw_main_screen(void)
{
    // NOTE this is only needed for the starting screen of the game
    update_terminal_size();

    printf(BOLD);
    center_text("  _____                     ______ _           _            ", term_cols);
    center_text(" /  ___|                    | ___ \\ |         | |           ", term_cols);
    center_text(" \\ `--. _ __   __ _  ___ ___| |_/ / | __ _ ___| |_ ___ _ __ ", term_cols);
    center_text("  `--. \\ '_ \\ / _` |/ __/ _ \\ ___ \\ |/ _` / __| __/ _ \\ '__|", term_cols);
    center_text(" /\\__/ / |_) | (_| | (_|  __/ |_/ / | (_| \\__ \\ ||  __/ |   ", term_cols);
    center_text(" \\____/| .__/ \\__,_|\\___\\___\\____/|_|\\__,_|___/\\__\\___|_|   ", term_cols);
    center_text("       | |                                                  ", term_cols);
    center_text("       |_|                                                  ", term_cols);
    printf(RESET);

    printf(YELLOW "\n");
    center_text("_____________|CONTROLS|_____________", term_cols);
    center_text("|       Press A to move left        |", term_cols);
    center_text("|      Press D to move right        |", term_cols);
    center_text("|         Press SPACE to shoot      |", term_cols);
    center_text("|     Press U for upgrade menu      |", term_cols);
    center_text("|         Press P to pause          |", term_cols);
    center_text(" |___________________________________|\n", term_cols);
    center_text("Press E to play", term_cols);
    center_text("Press Q to exit", term_cols);

    printf("\n" RED);
    center_text("WARNING!", term_cols);
    center_text("DO NOT USE Ctrl+C to exit the program!", term_cols);
    center_text("it may lead to unexpected behavior", term_cols);
    printf(RESET);
}

void draw_upgrade_screen()
{
    center_text(" _   _                           _          ", term_cols);
    center_text("| | | |_ __   __ _ _ __ __ _  __| | ___  ___", term_cols);
    center_text("| | | | '_ \\ / _` | '__/ _` |/ _` |/ _ \\/ __|", term_cols);
    center_text("| |_| | |_) | (_| | | | (_| | (_| |  __/\\__ \\", term_cols);
    center_text(" \\___/| .__/ \\__, |_|  \\__,_|\\__,_|\\___||___/", term_cols);
    center_text("      |_|    |___/                          ", term_cols);
    
    printf("\n");
    center_text("Press E to contnue", term_cols);
    center_text("Press P to pause", term_cols);
    printf(RED);
    center_text("Press Q to quit", term_cols);
    printf(RESET);
}

void draw_pause_screen(void)
{

    center_text("____                          _", term_cols);
    center_text("|  _ \\ __ _ _   _ ___  ___  __| |", term_cols);
    center_text("| |_) / _` | | | / __|/ _ \\/ _` |", term_cols);
    center_text("|  __/ (_| | |_| \\__ \\  __/ (_| |", term_cols);
    center_text("|_|   \\__,_|\\__,_|___/\\___|\\__,_|", term_cols);

    printf("\n");
    center_text("Press E to contnue", term_cols);
    center_text("Press U to upgrade", term_cols);
    printf(RED);
    center_text("Press Q to quit", term_cols);
    printf(RESET);
}

void exit_game(void)
{
    // add this in final build
    // clear_screen();

    printf("Exiting game...\n");
    printf("Thanks for playing my game!\n");

    // show the cursor again
    printf("\033[?25h");

    input_shutdown();
    fflush(stdout);
}