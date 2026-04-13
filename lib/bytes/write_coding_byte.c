/*
** EPITECH PROJECT, 2026
** write_coding_byte.c
** File description:
** Write coding byte
*/

#include "../my.h"
#include "../../ressource/op.h"

static int has_coding_byte(char *opcode)
{
    if (!my_strcmp(opcode, "live") || !my_strcmp(opcode, "zjmp") ||
        !my_strcmp(opcode, "fork") || !my_strcmp(opcode, "lfork"))
        return 0;
    return 1;
}

static int get_param_type(char *param)
{
    if (param[0] == 'r')
        return 1;
    if (param[0] == DIRECT_CHAR)
        return 2;
    return 3;
}

static unsigned char calc_coding_byte(custom_op_t *cmd)
{
    unsigned char byte = 0;
    int i = 0;
    int type;
    int nb_params = 0;

    while (cmd->params && cmd->params[nb_params])
        nb_params++;
    while (i < MAX_ARGS_NUMBER) {
        if (i < nb_params)
            type = get_param_type(cmd->params[i]);
        else
            type = 0;
        byte |= (type << (6 - i * 2));
        i++;
    }
    return byte;
}

void write_coding_byte(FILE *out, custom_op_t *cmd)
{
    unsigned char byte;

    if (!has_coding_byte(cmd->name))
        return;
    byte = calc_coding_byte(cmd);
    fwrite(&byte, 1, 1, out);
}
