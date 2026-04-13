/*
** EPITECH PROJECT, 2025
** f1.c
** File description:
** Functions for my_printf.
*/

#include "../my.h"

void my_putnbr(int nb)
{
    if (nb < 0){
        nb = nb * -1;
        my_putchar('-');
    }
    if (nb >= 10)
        my_putnbr(nb / 10);
    my_putchar(nb % 10 + 48);
}

void my_putunsnbr(unsigned int nb)
{
    if (nb >= 10)
        my_putunsnbr(nb / 10);
    my_putchar(nb % 10 + 48);
}

void my_putfloat(float nb)
{
    int dec = nb;

    my_putnbr(dec);
    my_putchar('.');
    nb -= dec;
    while (nb - dec != 0 && nb < 100000){
        nb *= 10;
        dec = nb;
    }
    while (dec % 10 >= 5)
        dec += 1;
    my_putnbr(dec);
}
