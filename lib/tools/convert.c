/*
** EPITECH PROJECT, 2026
** convert.c
** File description:
** convert vars
*/

#include "../my.h"

int str_to_int(char *str)
{
    int nb = 0;
    int neg = 0;

    if (str[0] == '-')
        neg = 1;
    for (int i = 0; str[i] != '\0'; i++){
        if (i == 0 && neg == 1)
            continue;
        if (str[i] < '0' || str[i] > '9')
            return -1;
        nb = nb * 10 + (str[i] - '0');
    }
    if (neg == 1)
        nb *= -1;
    return nb;
}

char *int_to_str(int nb)
{
    char *str = malloc(sizeof(16));
    char c;
    int i = 0;

    if (nb == 0)
        return ("0");
    while (nb > 0){
        str[i] = (nb % 10) + '0';
        i++;
        nb = nb / 10;
    }
    str[i] = '\0';
    i--;
    for (int j = 0; j < i; j++){
        c = str[j];
        str[j] = str[i];
        str[i] = c;
        i--;
    }
    return (str);
}
