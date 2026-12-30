#include "timer.h"

// again windows had to be different hehe
#ifdef _WIN32

#include <windows.h>

void limit_fps(int fps)
{
    if (fps <= 0)
        return;

    // store 64but int
    static LARGE_INTEGER frequency;
    static LARGE_INTEGER previous = {0};

    // retrieve frequency of perfomance counter (pc)
    if (frequency.QuadPart == 0)
        QueryPerformanceFrequency(&frequency);

    // retrive value of the pc
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);

    if (previous.QuadPart == 0)
    {
        previous = now;
        return;
    }

    // calculate elampsed time
    const double target = 1.0 / fps;

    double elapsed =
        (double)(now.QuadPart - previous.QuadPart) / frequency.QuadPart;

        // sleep program if needed
    if (elapsed < target)
    {
        double remaining = target - elapsed;

        if (remaining > 0.002)
        // first time in my life needing to leave 1 millisecond room for a sleep func
            Sleep((DWORD)((remaining - 0.001) * 1000.0));
        // we subtract 1 millisecond so we dont overshoot the fps

        // wait until the actual target duration has passed
        do
        {
            QueryPerformanceCounter(&now);

            elapsed =
                (double)(now.QuadPart - previous.QuadPart) /
                frequency.QuadPart;

        } while (elapsed < target);
    }

    previous = now;
}

// get current time in seconds
double get_time(void)
{
    static LARGE_INTEGER frequency;
    
    // prevent repeated calls
    static int initialized = 0;
    if (!initialized)
    {
        QueryPerformanceFrequency(&frequency);
        initialized = 1;
    }

    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);

    // give time in seconds
    return (double)now.QuadPart / frequency.QuadPart;
}

#else
#include <time.h>

void limit_fps(int fps)
{
    // we use static to preserve the value between func calls
    static struct timespec previous = {0};
    struct timespec now;

    // we retrieve the current time with the monotonic clock
    // we use that clock so if suddenly the calendar on the device changes
    // this timer wont break from that change
    clock_gettime(CLOCK_MONOTONIC, &now);
    if (previous.tv_sec == 0 && previous.tv_nsec == 0)
    {
        previous = now;
        return;
    }

    // 1e9 = 10^9
    double elapsed = (now.tv_sec - previous.tv_sec) + (now.tv_nsec - previous.tv_nsec) / 1e9;
    double remaining = (1.0 / fps) - elapsed;

    // sleep to reach the target fps
    if (remaining > 0)
    {
        struct timespec sleep_time = {
            .tv_sec = (time_t)remaining,
            .tv_nsec = (long)((remaining - (time_t)remaining) * 1e9)};
        nanosleep(&sleep_time, NULL);
    }
    previous = now;
}

double get_time(void)
{
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return now.tv_sec + now.tv_nsec / 1e9;
}

#endif