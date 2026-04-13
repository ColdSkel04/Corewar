/*
** EPITECH PROJECT, 2026
** endian.c
** File description:
** Convert to big endian
*/

unsigned int my_htonl(unsigned int value)
{
    return ((value & 0xFF000000) >> 24) |
        ((value & 0x00FF0000) >> 8) |
        ((value & 0x0000FF00) << 8) |
        ((value & 0x000000FF) << 24);
}
