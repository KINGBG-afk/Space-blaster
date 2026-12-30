#include "upgrades.h"
#include "save.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// windows just had to be different ig
#ifdef _WIN32
#include <windows.h>
#include <direct.h>

#define PATH_SEPARATOR '\\'

#else
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>

#define PATH_SEPARATOR '/'

#endif

static int create_directory(const char *path)
{
#ifdef _WIN32
    if (CreateDirectoryA(path, NULL))
    {
        return 1;
    }

    return GetLastError() == ERROR_ALREADY_EXISTS;
#else

    if (mkdir(path, 0700) == 0)
        return 1;

    return errno == EEXIST;
#endif
}

static int create_directories(char *path)
{
    size_t len = strlen(path);

    for (size_t i = 1; i < len; i++)
    {
        if (path[i] == '/' || path[i] == '\\')
        {
            // skip the drive root on Windows, e.g. "C:"
            if (path[i - 1] == ':')
                continue;

            char separator = path[i];
            path[i] = '\0';

            int ok = create_directory(path);

            path[i] = separator;

            if (!ok)
                return 0;
        }
    }

    return create_directory(path);
}
// all this just to get the correct save directory ;_;
int get_save_path(char *buffer, size_t size, int slot)
{
    if (slot < 1 || slot > MAX_SAVE_SLOTS)
        return 0;

    char base_dir[512];

#ifdef _WIN32
    const char *local = getenv("LOCALAPPDATA");

    if (local == NULL || *local == '\0')
        return 0;

    if (snprintf(base_dir, sizeof(base_dir), "%s", local) >= (int)sizeof(base_dir))
        return 0;
#else
    char *xdg = getenv("XDG_DATA_HOME");

    if (xdg != NULL && xdg[0] == '/')
    {
        if (snprintf(base_dir, sizeof(base_dir), "%s", xdg) >= (int)sizeof(base_dir))
            return 0;
    }
    else
    {
        // ignore XDG_DATA_HOME if its empty or relative
        const char *home = getenv("HOME");

        if (home == NULL || *home == '\0')
            return 0;

        if (snprintf(base_dir, sizeof(base_dir), "%s/.local/share", home) >= (int)sizeof(base_dir))
            return 0;
    }
#endif

    char directory[1024];

    if (snprintf(directory, sizeof(directory), "%s%cSpace-Blaster", base_dir, PATH_SEPARATOR) >= (int)sizeof(directory))
        return 0;

    if (!create_directories(directory))
        return 0;

    if (snprintf(buffer, size, "%s%csave_%d.dat", directory, PATH_SEPARATOR, slot) >= (int)size)
        return 0;

    return 1;
}

int save_game_state(SaveData *data, int slot)
{
    char path[1024];

    if (!get_save_path(path, sizeof(path), slot))
        return 0;

    FILE *file = fopen(path, "w");

    if (file == NULL)
        return 0;

    // write our signature along with the version and the data that needs to be saved
    fprintf(file, "SPACE_BLASTER 1\n");
    fprintf(file, "%d\n", data->coins);
    fprintf(file, "%d\n", data->score);
    fprintf(file, "%d\n", data->wave);

    // we have 4 upgrades in total so 4 it is
    for (int i = 0; i < UPGRADE_COUNT; i++)
        fprintf(file, "%d\n", data->upgrade_levels[i]);

    fclose(file);
    return 1;
}

int load_game_state(SaveData *data, int slot)
{
    char path[1024];
    char signature[32];
    int version;

    if (!get_save_path(path, sizeof(path), slot))
        return 0;

    FILE *file = fopen(path, "r");

    if (file == NULL)
        return 0;

    if (fscanf(file, "%31s %d", signature, &version) != 2 ||
        strcmp(signature, "SPACE_BLASTER") != 0 || version != 1)
    {
        fclose(file);
        return 0;
    }

    // temp object to store the data
    SaveData tmp;

    if (fscanf(file, "%d", &tmp.coins) != 1 ||
        fscanf(file, "%d", &tmp.score) != 1 ||
        fscanf(file, "%d", &tmp.wave) != 1)
    {
        fclose(file);
        return 0;
    }

    for (int i = 0; i < UPGRADE_COUNT; i++)
    {
        if (fscanf(file, "%d", &tmp.upgrade_levels[i]) != 1)
        {
            fclose(file);
            return 0;
        }
    }

    fclose(file);

    // check if saved data is valid
    if (tmp.coins < 0 || tmp.score < 0)
        return 0;

    for (int i = 0; i < UPGRADE_COUNT; i++)
    {
        if (tmp.upgrade_levels[i] < 1)
            return 0;
    }

    *data = tmp;
    return 1;
}

int save_exists(int slot)
{
    char path[1024];

    if (!get_save_path(path, sizeof(path), slot))
        return 0;

    FILE *file = fopen(path, "r");

    if (file == NULL)
        return 0;

    fclose(file);
    return 1;
}
void save_current_state(int slot, int coins, int score, int wave)
{
    SaveData data;
    data.coins = coins;
    data.score = score;
    data.wave = wave;

    for (int i = 0; i < UPGRADE_COUNT; i++)
        data.upgrade_levels[i] = upgrades[i].level;

    save_game_state(&data, slot);
}