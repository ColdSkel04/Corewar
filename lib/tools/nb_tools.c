/*
** EPITECH PROJECT, 2026
** nb.c
** File description:
** change nb
*/

#include "../my.h"

float my_sqrt(float nb)
{
    float guess = 0;
    float prev = 0;

    if (nb < 0)
        return -1.0;
    if (nb == 0)
        return 0.0;
    guess = nb / 2.0;
    for (int i = 0; i < 50; i++){
        prev = guess;
        guess = 0.5 * (guess + nb / guess);
        if (prev == guess)
            break;
    }
    return guess;
}
