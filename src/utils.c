#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "utils.h"
#include <unistd.h>

unsigned short term_cols = MIN_COLS;
unsigned short term_rows = MIN_ROWS;

// gotta love how windows is trying to be different
#ifdef _WIN32
#include <conio.h>
#include <windows.h>
char get_char(void)
{
    return _getch();
}

#else
#include <sys/ioctl.h>
#include <termios.h>
char get_char()
{
    struct termios oldt, newt;
    char ch;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;

    newt.c_lflag &= ~(ICANON | ECHO);

    newt.c_cc[VMIN] = 1;
    newt.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif

void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void center_text(const char *s, int n)
{
    printf("%*s\n", (n + (int)strlen(s)) / 2, s);
}

void center_text_width(const char *s, int n)
{
    int len = (int)strlen(s);

    if (len >= n)
    {
        printf("%.*s", n, s);
        return;
    }

    int padding = (n - len) / 2;

    printf("%*s%s%*s", padding, "", s, n - padding - len, "");
}

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

int terminal_size_ok(void)
{
    int cols, rows;

#ifdef _WIN32

    // structure containing console info
    CONSOLE_SCREEN_BUFFER_INFO csbi;

    // with this we tell windows we want the std output stream
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    // retrieve console info
    if (!GetConsoleScreenBufferInfo(console, &csbi))
        return 0;

    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

#else

    // struct to store terminal dimensions
    struct winsize ws;

    // retrieve console info
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1)
        return 0;

    cols = ws.ws_col;
    rows = ws.ws_row;
#endif

    return cols >= MIN_COLS && rows >= MIN_ROWS + STATS_ROWS;
}

int update_terminal_size(void)
{
    int cols, rows;

#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;

    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    if (!GetConsoleScreenBufferInfo(console, &csbi))
        return 1;

    cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

#else
    struct winsize ws;

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1)
        return 1;

    cols = ws.ws_col;
    rows = ws.ws_row;
#endif

    term_cols = cols;
    term_rows = rows;

    return 0;
}

int can_pay(int coins, int price)
{
    if (coins >= price)
    {
        coins -= price;
        return 1;
    }
    return 0;
}