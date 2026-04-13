/*
** EPITECH PROJECT, 2026
** type param
** File description:
** give param types
*/

#include "../lib/my.h"
#include "../ressource/op.h"

int is_reg(char *str)
{
    if (str[0] != 'r' || str[1] == '\0')
        return 0;
    if (str[1] < '0' || str[1] > '9')
        return 0;
    if (str[2] != '\0' && (str[3] != '\0' || str[2] < '0' || str[2] > '6'))
        return 0;
    return 1;
}

int is_dir(char *str)
{
    if (str[0] == '\0' || str[1] == '\0' || str[0] != DIRECT_CHAR)
        return 0;
    for (int i = 1; str[i] != '\0'; i++){
        if (i == 1 && str[i] == LABEL_CHAR)
            break;
        if (str[i] < '0' || str[i] > '9')
            return 0;
    }
    if (str[1] != LABEL_CHAR)
        return 1;
    for (int i = 2; str[i] != '\0'; i++){
        if ((str[i] < 'a' || str[i] > 'z') && (str[i] < '1' || str[i] > '9')
            && str[i] != '_')
            return 0;
    }
    return 1;
}

int is_indir(char *str)
{
    if (str[0] == '\0')
        return 0;
    for (int i = 0; str[i] != '\0'; i++){
        if (i == 0 && str[i] == LABEL_CHAR)
            break;
        if (str[i] < '0' || str[i] > '9')
            return 0;
    }
    if (str[0] != LABEL_CHAR)
        return 1;
    for (int i = 1; str[i] != '\0'; i++){
        if ((str[i] < 'a' || str[i] > 'z') && (str[i] < '1' || str[i] > '9')
            && str[i] != '_')
            return 0;
    }
    return 1;
}
