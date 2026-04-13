/*
** EPITECH PROJECT, 2026
** mysh.c
** File description:
** Main for minishell.c
*/

#include "../my.h"

int nb_char_in_str(char *str, char c)
{
    int nb = 0;

    for (int i = 0; str[i] != '\0'; i++){
        if (str[i] == c)
            nb++;
    }
    return nb;
}

int is_str_empty(char *str)
{
    if (str[0] == '\0')
        return 1;
    for (int i = 0; str[i] != '\0'; i++){
        if (str[i] != ' ' && str[i] != '\n' && str[i] != '\t')
            return 0;
    }
    return 1;
}
