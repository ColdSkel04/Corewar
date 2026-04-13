/*
** EPITECH PROJECT, 2026
** utils.c
** File description:
** Utility functions for compilation
*/

#include "../my.h"

int has_coding_byte(char *opcode)
{
    if (!opcode)
        return 0;
    if (!my_strcmp(opcode, "live") || !my_strcmp(opcode, "zjmp") ||
        !my_strcmp(opcode, "fork") || !my_strcmp(opcode, "lfork"))
        return 0;
    return 1;
}

int is_index_instruction(char *opcode)
{
    if (!opcode)
        return 0;
    if (!my_strcmp(opcode, "sti") || !my_strcmp(opcode, "ldi") ||
        !my_strcmp(opcode, "fork") || !my_strcmp(opcode, "lfork") ||
        !my_strcmp(opcode, "lldi") || !my_strcmp(opcode, "zjmp"))
        return 1;
    return 0;
}

int get_param_size(char *param, int is_index)
{
    if (param[0] == 'r')
        return 1;
    if (param[0] == DIRECT_CHAR)
        return is_index ? IND_SIZE : DIR_SIZE;
    return IND_SIZE;
}

int count_params(char **params)
{
    int count = 0;

    if (!params)
        return 0;
    while (params[count])
        count++;
    return count;
}
