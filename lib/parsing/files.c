/*
** EPITECH PROJECT, 2025
** function_settingup.c
** File description:
** Functions for settingup.
*/

#include "../my.h"

int my_filelen(const char *filename)
{
    int lenght = 0;
    int fd = open(filename, O_RDONLY);
    char str[1];

    if (fd == -1)
        return 84;
    while (read(fd, str, 1) > 0)
        lenght++;
    close(fd);
    return lenght;
}
