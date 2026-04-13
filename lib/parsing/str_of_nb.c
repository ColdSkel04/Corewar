/*
** EPITECH PROJECT, 2026
** errors.c
** File description:
** Handle errors.
*/

#include "../my.h"

int is_int(char *str)
{
    for (int i = 0; str[i] != '\0'; i++){
        if (i == 0 && str[i] == '-')
            continue;
        if (str[i] < '0' || str[i] > '9')
            return 0;
    }
    return 1;
}

int is_float(char *str)
{
    int coma = 0;

    for (int i = 0; str[i] != '\0'; i++){
        if (str[i + 1] == '\0' && str[i] == '.')
            return 0;
        if (str[i] == '.'){
            coma++;
            continue;
        }
        if (str[i] < '0' || str[i] > '9' || coma >= 2)
            return 0;
    }
    if (coma >= 2)
        return 0;
    return 1;
}
