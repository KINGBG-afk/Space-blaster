#include "utils.h"
#include "colors.h"

// game.c was getting big so i moved the drawing logic here
#ifndef RENDER_H
#define RENDER_H
#define CARD_WIDTH 12
#define CARD_HEIGHT 14
#define CARD_COUNT 4
#define CARD_INNER_WIDTH (CARD_WIDTH - 2)
#define CARD_GAP 2
void draw_main_screen(void)
{
    // NOTE this func call is only needed for the starting screen of the game
    // it is not my responsability to fix it always after you resize the window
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
    center_text("|___________________________________|", term_cols);
    printf(RESET"\n\n");
    center_text("Press a number (1-3) to select a save slot and play", term_cols);
    center_text("Press S to save game at any time", term_cols);
    center_text("Press Q to exit", term_cols);
}

void draw_warning()
{
    printf("\n" RED);
    center_text("WARNING!", term_cols);
    center_text("DO NOT USE Ctrl+C to exit the program!", term_cols);
    center_text("it may lead to unexpected behavior", term_cols);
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
    center_text("Press S to save game", term_cols);
    printf(RED);
    center_text("Press Q to quit", term_cols);
    printf(RESET);
}

void draw_upgrade_screen(void)
{
    center_text(" _   _                           _          ", term_cols);
    center_text("| | | |_ __   __ _ _ __ __ _  __| | ___  ___", term_cols);
    center_text(" | | | | '_ \\ / _` | '__/ _` |/ _` |/ _ \\/ __|", term_cols);
    center_text(" | |_| | |_) | (_| | | | (_| | (_| |  __/\\__ \\", term_cols);
    center_text("  \\___/| .__/ \\__, |_|  \\__,_|\\__,_|\\___||___/", term_cols);
    center_text("       |_|    |___/                          ", term_cols);

    printf("\n");
    center_text("Press E to contnue", term_cols);
    center_text("Press P to pause", term_cols);
    printf(RED);
    center_text("Press Q to quit", term_cols);
    printf(RESET);
}

void draw_game_over_screen(void)
{
    center_text("  ____                       ___                 ", term_cols);
    center_text(" / ___| __ _ _ __ ___   ___ / _ \\__   _____ _ __ ", term_cols);
    center_text("| |  _ / _` | '_ ` _ \\ / _ \\ | | \\ \\ / / _ \\ '__|", term_cols);
    center_text("| |_| | (_| | | | | | |  __/ |_| |\\ V /  __/ |   ", term_cols);
    center_text(" \\____|\\__,_|_| |_| |_|\\___|\\___/  \\_/ \\___|_|   ", term_cols);

    printf("\n\n");
    center_text("Press R to restart", term_cols);
    printf(RED);
    center_text("Press Q to quit", term_cols);
    printf(RESET);
}

void print_card_border(void)
{
    printf("|");
    for (int i = 0; i < CARD_INNER_WIDTH; i++)
        printf("-");

    printf("|");
}

void print_card_line(const char *text)
{
    printf("|");
    center_text_width(text, CARD_INNER_WIDTH);
    printf("|");
}

void print_shop_row(const char *texts[], int count)
{
    for (int i = 0; i < count; i++)
    {
        print_card_line(texts[i]);

        if (i < count - 1)
            printf("%*s", CARD_GAP, "");
    }

    printf("\n");
}

void print_shop_borders(int count)
{
    for (int i = 0; i < count; i++)
    {
        print_card_border();

        if (i < count - 1)
            printf("%*s", CARD_GAP, "");
    }

    printf("\n");
}

#endif