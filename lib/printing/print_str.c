/*
** EPITECH PROJECT, 2026
** print_str.c
** File description:
** print chars
*/

#include "../my.h"

void my_putchar(char c)
{
    write(1, &c, 1);
}

void my_putstr(char *str)
{
    while (*str != '\0') {
        my_putchar(*str);
        str++;
    }
}
