/*
** EPITECH PROJECT, 2026
** positions.c
** File description:
** calculate positions
*/

#include "../my.h"
#include "../../ressource/op.h"

extern const op_t op_tab[];

static int has_coding_byte(char *opcode)
{
    if (!my_strcmp(opcode, "live") || !my_strcmp(opcode, "zjmp") ||
        !my_strcmp(opcode, "fork") || !my_strcmp(opcode, "lfork") ||
        !my_strcmp(opcode, "st"))
        return 0;
    return 1;
}

static int is_index_instruction(char *opcode)
{
    if (!my_strcmp(opcode, "sti") || !my_strcmp(opcode, "ldi") ||
        !my_strcmp(opcode, "fork") || !my_strcmp(opcode, "lfork") ||
        !my_strcmp(opcode, "lldi") || !my_strcmp(opcode, "zjmp"))
        return 1;
    return 0;
}

static int get_param_size(char *param, int is_index, char *opcode)
{
    if (param[0] == 'r')
        return 1;
    if (param[0] == DIRECT_CHAR)
        return is_index ? IND_SIZE : DIR_SIZE;
    if (!my_strcmp(opcode, "st"))
        return 1;
    return IND_SIZE;
}

int calc_instr_size(custom_op_t *cmd)
{
    int size = 1;
    int i = 0;
    int nb_params = 0;
    int is_idx;

    if (!cmd->name)
        return 0;
    is_idx = is_index_instruction(cmd->name);
    size += has_coding_byte(cmd->name) ? 1 : 0;
    while (cmd->params && cmd->params[nb_params])
        nb_params++;
    while (i < nb_params) {
        size += get_param_size(cmd->params[i], is_idx, cmd->name);
        i++;
    }
    return size;
}

static void update_label_pos(factory_t *factory, int idx, int pos)
{
    int i = 0;

    while (i < factory->nb_command) {
        if (factory->commands[i]->label && factory->commands[idx]->label &&
            !my_strcmp(factory->commands[i]->label,
                factory->commands[idx]->label))
            factory->commands[i]->position = pos;
        i++;
    }
}

void calculate_all_positions(factory_t *factory)
{
    int i = 0;
    int pos = 0;

    while (i < factory->nb_command) {
        factory->commands[i]->position = pos;
        if (factory->commands[i]->label)
            update_label_pos(factory, i, pos);
        pos += calc_instr_size(factory->commands[i]);
        i++;
    }
}
