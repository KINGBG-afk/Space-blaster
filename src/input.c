#include "input.h"

#if defined(_WIN32) || defined(_WIN64)

#include <conio.h>

// nothing required for the 2 funcs on windows
void input_init(void)
{
}

void input_shutdown(void)
{
}

int input_poll(void)
{
    if (_kbhit())
        return _getch();

    return -1;
}

#else

#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#include <stdlib.h>

static struct termios oldt;

// restore original terminal settings
// this is why we warn the user to not use Ctrl+C
void input_shutdown(void)
{
    // STDIN_FILENO - standart input
    // TCSANOW - apply changes eimmediatly
    // &oldt - is the normal terminal settings
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

void input_init(void)
{
    struct termios newt;

    // retrive current terminal settings
    tcgetattr(STDIN_FILENO, &oldt);

    newt = oldt;

    // c_lflag contains the flags
    // ICANON - enables canonical input - they dont wait for enter to be pressed
    // ECHO makes the terminal automatically display typed characters
    // we disable them
    newt.c_lflag &= ~(ICANON | ECHO);

    // VMIN - min characters required before terminal returns something
    // VTIME - timeout reading - 0 meaning dont wait for timeout
    newt.c_cc[VMIN] = 0;
    newt.c_cc[VTIME] = 0;

    // apply new settings
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    // executes input_shutdown() automatically at program exit
    atexit(input_shutdown);
}

int input_poll(void)
{
    // collection of file descriptors
    fd_set set;

    // this will decide how long select() will wait
    struct timeval timeout;

    // removes any left over file descriptors
    FD_ZERO(&set);

    // adds a new file descriptor
    FD_SET(STDIN_FILENO, &set);

    // set waiting time for select
    timeout.tv_sec = timeout.tv_usec = 0;

    // check if input is available without blocking the program
    if (select(STDIN_FILENO + 1, &set, NULL, NULL, &timeout) > 0)
    {
        char c;
        // with read() we read exacly 1 byte from standart input
        // and store the result in "c" and
        if (read(STDIN_FILENO, &c, 1) == 1)
            return c;
    }
    return -1;
}

#endif