/*
** EPITECH PROJECT, 2025
** functions.c
** File description:
** Functions for my_ls.
*/

#include "../my.h"

int my_strcmp(char *s1, char *s2)
{
    int i = 0;

    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i])
            return (s1[i] - s2[i]);
        i++;
    }
    return (s1[i] - s2[i]);
}

int my_strcmp_to(char *s1, char *s2)
{
    int i = 0;

    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i])
            return (s1[i] - s2[i]);
        i++;
    }
    return (s1[i] - s2[i]);
}

int my_conststrlen(const char *string)
{
    int i = 0;

    while (string[i] != '\0')
        i++;
    return i;
}

int my_strlen(char *string)
{
    int i = 0;

    while (string[i] != '\0')
        i++;
    return i;
}
