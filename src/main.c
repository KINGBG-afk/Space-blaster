// this is a message to future me:
//      hate on windows like your life depends on it
// reason:
// i had to grow this project with 200 lines of code just bc it wont compile on windows

#include <stdio.h>
#include "game.h"
#include "utils.h"

#ifdef __WIN32

#include <windows.h>
static void wait_for_resize(void)
{
    Sleep(1000);
}
#else
#include <time.h>

static void wait_for_resize(void)
{
    struct timespec delay = {
        .tv_sec = 0,
        .tv_nsec = 100000000};

    nanosleep(&delay, NULL);
}
#endif

int main(void)
{
    // before anything starts
    // hide the cursor
    printf("\033[?25l");

    while (!terminal_size_ok())
    {
        clear_screen();
        printf("Game needs to be at least %u columns and %u rows big\n", MIN_COLS, MIN_ROWS + STATS_ROWS);
        printf("Make the window bigger!\n");
        wait_for_resize();
    }

    clear_screen();
    start_game();
    return 0;
}