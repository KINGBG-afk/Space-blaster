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
#include "render.h"
#include "drop.h"
#include "save.h"

int paused = 0;
int upgrade = 0;
int running = 0;
int score = 0;
int selected_slot = 0;
int current_wave = 0;
int slot_valid[MAX_SAVE_SLOTS] = {0};

// TODO next step is to test it on windows - i hate it

// this is what the player will see
// MIN_ROWS + 1 is for the border - same for MIN_COLS but we also add a null character
char game_screen[MIN_ROWS + 1][MIN_COLS + 2];
char stats_screen[STATS_ROWS + 1][MIN_COLS + 1];

void start_game(void)
{

    // TODO force the user to select a save slot and show it to him
    SaveData slot_data[MAX_SAVE_SLOTS];
    int slot_available[MAX_SAVE_SLOTS];
    char slot_text[MAX_SAVE_SLOTS][128];

    draw_main_screen();
    center_text("Select your save slot", term_cols);

    for (int i = 0; i < MAX_SAVE_SLOTS; i++)
    {
        int slot_number = 1 + i;

        slot_available[i] = save_exists(slot_number);

        if (slot_available[i])
        {
            // load the save
            if (load_game_state(&slot_data[i], slot_number))
            {
                // this prevents selecting corrupted saves
                slot_valid[i] = i;

                snprintf(slot_text[i], sizeof(slot_text[i]),
                         "Slot %d: Coins: %d; Score %d",
                         slot_number,
                         slot_data[i].coins,
                         slot_data[i].score);
            }
            // if it fails that means its corrupted
            else
                snprintf(slot_text[i], sizeof(slot_text[i]),
                         "Slot %d: Corrupted save", slot_number);
        }
        // wow we found a free slot
        else
            snprintf(slot_text[i], sizeof(slot_text[i]), "Slot %d: Empty", slot_number);

        center_text(slot_text[i], term_cols);
    }

    draw_warning();

    char ch;
    // make it instead of 'e' to select a slot and continue
    while (1)
    {
        ch = get_char();
        if (ch == 'q')
        {
            exit_game();
            return;
        }

        if (ch >= '1' && ch <= '3')
        {
            int index = ch - '1';

            if (slot_valid[index])
                selected_slot = index + 1;

            if (selected_slot > 0 && selected_slot < 4)
            {
                SaveData *data = &slot_data[selected_slot - 1];

                coins = data->coins;
                score = data->score;

                for (int i = 0; i < UPGRADE_COUNT; i++)
                    upgrades[i].level = data->upgrade_levels[i];
            }
            break;
        }
    }

    run();
}

void run()
{
    running = 1;

    // needed for random behaiviorq
    srand(time(NULL));

    double fire_timer = upgrades[FIRE_RATE].value;

    // used to write player statistics
    char score_buffer[14] = {0};
    char health_buffer[128] = {0};
    char coins_buffer[10] = {0};
    char wave_buffer[12] = {0};

    Player player = {
        .x = 10,
        .y = MIN_ROWS - PLAYER_HEIGHT - 1, // move to the bottom of the screen
        .health = 5,
        .damage = 20,
    };

    // bullets update 20 times a second so we need to limit it
    int control_bullet_update = 0;

    input_init();
    clear_screen();
    start_new_wave();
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

                switch (ch)
                {
                case 'e':
                    paused = 0;
                    break;
                case 'u':
                    paused = 0;
                    upgrade = 1;
                    break;
                case 's':
                    save_current_state(selected_slot, coins, score);
                    break;
                case 'q':
                    running = 0;
                    break;
                }
            }

            continue;
        }

        if (upgrade == 1)
        {
            clear_screen();
            draw_upgrade_screen();

            const int count = UPGRADE_COUNT;

            const char *titles[] = {
                "SHIELD",
                "FIRE RATE",
                "HEAL",
                "DAMAGE"};

            const char *desc1[] = {
                "Absorb",
                "Shoot",
                "Restore",
                "Deal 2x"};

            const char *desc2[] = {
                "damage",
                "faster",
                "2 HP",
                "damage"};

            char prices[UPGRADE_COUNT][12];

            for (int i = 0; i < count; i++)
            {
                snprintf(prices[i], sizeof(prices[i]),
                         "[%d]", get_upgrade_price(i));
            }

            printf("Coins: %d\n\n", coins);

            print_shop_borders(count);
            print_shop_row(titles, count);

            // Empty row
            const char *empty[] = {"", "", "", ""};
            print_shop_row(empty, count);

            // descriptions
            print_shop_row(desc1, count);
            print_shop_row(desc2, count);
            print_shop_row(empty, count);

            // prices
            const char *price_ptrs[UPGRADE_COUNT];

            for (int i = 0; i < count; i++)
                price_ptrs[i] = prices[i];

            print_shop_row(price_ptrs, count);
            print_shop_borders(count);

            printf("\n");
            printf("     [1]          [2]          [3]          [4]");
            fflush(stdout);

            while (upgrade && running)
            {
                char ch = get_char();

                // BUG: screen not updating when buying
                switch (ch)
                {
                case 'e':
                    upgrade = 0;
                    break;
                case 'p':
                    upgrade = 0;
                    paused = 1;
                    break;
                case 'q':
                    running = 0;
                    break;

                case '1':
                    if (can_pay(get_upgrade_price(SHIELD)))
                    {
                        upgrade_sheild();
                    }

                    break;
                case '2':
                    if (can_pay(get_upgrade_price(FIRE_RATE)))
                    {
                        upgrade_fire_rate();
                    }
                    break;
                case '3':
                    if (can_pay(get_upgrade_price(HEAL)))
                    {
                        upgrade_heal();
                    }
                    break;
                case '4':
                    if (can_pay(get_upgrade_price(DOUBLE_DAMAGE)))
                    {
                        upgrade_double_damage();
                    }
                    break;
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

            // game cannot be paused and in the upgrade menu at the same time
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

            case 's':
                save_current_state(selected_slot, coins, score);
                break;
            }
        }

        // build player statistics
        snprintf(score_buffer, sizeof(score_buffer), "Score: %d", score);
        snprintf(coins_buffer, sizeof(coins_buffer), "Coins: %d", coins);
        snprintf(wave_buffer, sizeof(wave_buffer), "Wave: %d", current_wave);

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

        if (upgrades[SHIELD].active)
            draw_sheild(&player);

        draw_drops();
        draw_game_screen();

        clear_stats_array();
        draw_stats(1, 0, score_buffer);
        draw_stats(1, 1, coins_buffer);
        draw_stats_screen();

        // HACK: what im doing is not recomended at all
        // please do not take the following 2 lines of code as insparation
        printf("\033[%d;%dH", MIN_ROWS + 1, (term_cols / 2) + 25);
        printf(RED "%s" RESET, health_buffer);

        // put this direcly under the health
        printf("\033[%d;%dH", MIN_ROWS + 2, (term_cols / 2) + 25);
        printf(wave_buffer);

        fflush(stdout);

        // update game elements
        // bullets
        if (!control_bullet_update)
        {
            update_bullets(&player, &score);

            // bullets update every 2 frames
            control_bullet_update = 2;
        }
        else
            control_bullet_update--;

        // player
        fire_timer += 1.0 / FPS;
        if (fire_timer >= upgrades[FIRE_RATE].value)
        {
            spawn_bullet(PLAYER, player.x + 2, player.y - 1, NORMAL);
            fire_timer -= upgrades[FIRE_RATE].value;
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

        // moves drops the same speed as bullets
        if (!control_bullet_update)
        {
            update_drops(&player);
        }

        update_double_damage();

        if (count_enemies_alive() == 0)
            start_new_wave();

        if (player.health <= 0)
        {
            clear_screen();
            draw_game_over_screen();
            char ch;
            while ((ch = get_char()) != 'r')
            {
                ch = get_char();
                if (ch == 'q')
                {
                    exit_game();
                    return;
                }

                // reset EVERYTHING
                if (ch == 'r')
                {
                    current_wave = 0;
                    coins = 0;
                    score = 0;
                    selected_slot = 0;
                    reset_player(&player);
                    reset_upgrades(upgrades);

                    for (int i = 0; i < MAX_BULLETS; i++)
                        bullets[i].alive = 0;

                    for (int i = 0; i < MAX_DROPS; i++)
                        drops[i].alive = 0;

                    for (int i = 0; i < MAX_ENEMIES; i++)
                        enemies[i].alive = 0;

                    // bug: technically from this point you call get a stack overflow error
                    // but i dont think someone will play the game long enough for that
                    input_shutdown();
                    fflush(stdout);
                    start_game();
                    return;
                }
            }
        }
        limit_fps(FPS);
    }
    exit_game();
}

int can_pay(int price)
{
    if (coins >= price)
    {
        coins -= price;
        return 1;
    }
    return 0;
}

void start_new_wave(void)
{
    current_wave++;
    int enemy_count = 5 + (current_wave - 1) * 2;

    // i manually did the math and yes its 13
    int enemies_per_row = 13;

    if (enemy_count > MAX_ENEMIES)
        enemy_count = MAX_ENEMIES;

    for (int i = 0; i < enemy_count; i++)
    {
        EnemyType type = get_random_enemy();

        int row = i / enemies_per_row;
        int col = i % enemies_per_row;

        // it looks better when there is 2 spaces between enemies
        int x = 2 + col * (get_enemy_width(type) + 2);
        int y = 1 + row * 2;

        spawn_enemy(x, y, type);
    }
}

void clear_screen_array(void)
{
    for (int y = 0; y < MIN_ROWS; y++)
    {
        int border_row = (y == 0 || y == MIN_ROWS - 1);

        memset(game_screen[y], border_row ? '|' : '.', MIN_COLS);
        game_screen[y][0] = game_screen[y][MIN_COLS - 1] = '|';

        game_screen[y][MIN_COLS] = '\0';
    }
}

void clear_stats_array(void)
{
    for (int y = 0; y < STATS_ROWS; y++)
    {
        memset(stats_screen[y], ' ', MIN_COLS);
        int border_row = (y == STATS_ROWS - 1);

        memset(stats_screen[y], border_row ? '|' : ' ', MIN_COLS);
        stats_screen[y][0] = stats_screen[y][MIN_COLS - 1] = '|';

        stats_screen[y][MIN_COLS] = '\0';
    }
}

// maybe these will be moved to render.h too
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

void draw_player(Player *player)
{
    for (int y = 0; y < PLAYER_HEIGHT; y++)
    {
        for (int x = 0; x < PLAYER_WIDTH; x++)
        {
            char c = player_model[y][x];
            if (c != ' ')
                game_screen[player->y + y][player->x + x] = c;
        }
    }
}

// please dont question me about this part
void draw_sheild(Player *player)
{
    char *sheild_model = "/----\\";
    for (int y = 0; y < 6; y++)
        game_screen[player->y - 2][(player->x + y) - 1] = sheild_model[y];
}

void draw_drops(void)
{
    for (int i = 0; i < MAX_DROPS; i++)
    {
        if (!drops[i].alive)
            continue;

        char symbol;
        switch (drops[i].upgrade_id)
        {
        case SHIELD:
            symbol = 'S';
            break;

        case HEAL:
            symbol = 'H';
            break;

        case DOUBLE_DAMAGE:
            symbol = 'D';
            break;

        default:
            continue;
        }
        game_screen[drops[i].y][drops[i].x] = symbol;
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
                    game_screen[screen_y][screen_x] = model[y][x];
            }
        }
    }
}

void draw_bullets(void)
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

void draw_game_screen(void)
{
    // moves cursor to the top of the console ready to print the game state
    printf("\033[H");

    for (int y = 0; y < MIN_ROWS; y++)
    {
        center_text(game_screen[y], term_cols);
    }
}

void draw_stats_screen(void)
{
    for (int y = 0; y < STATS_ROWS; y++)
    {
        center_text(stats_screen[y], term_cols);
    }
}

void reset_player(Player *player)
{
    player->x = 10;
    player->y = MIN_ROWS - PLAYER_HEIGHT - 1;
    player->health = 5;
    player->damage = 1;
}

void exit_game(void)
{
    clear_screen();
    printf("Exiting game...\n");
    printf("Thanks for playing my game!\n");

    // show the cursor again
    printf("\033[?25h");

    input_shutdown();
    fflush(stdout);
}