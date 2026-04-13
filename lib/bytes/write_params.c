/*
** EPITECH PROJECT, 2026
** write_params.c
** File description:
** Write instruction parameters
*/

#include "../my.h"
#include "../../ressource/op.h"

static int is_index_instruction(char *opcode)
{
    if (!my_strcmp(opcode, "sti") || !my_strcmp(opcode, "ldi") ||
        !my_strcmp(opcode, "fork") || !my_strcmp(opcode, "lfork") ||
        !my_strcmp(opcode, "lldi") || !my_strcmp(opcode, "zjmp"))
        return 1;
    return 0;
}

static int get_param_size(char *param, int is_index)
{
    if (param[0] == 'r')
        return 1;
    if (param[0] == DIRECT_CHAR)
        return is_index ? IND_SIZE : DIR_SIZE;
    return IND_SIZE;
}

static char *clean_label_name(char *label_name)
{
    char *clean = NULL;

    if (label_name[my_strlen(label_name) - 1] == LABEL_CHAR) {
        clean = my_strcpy(label_name);
        clean[my_strlen(clean) - 1] = '\0';
        return clean;
    }
    return NULL;
}

static int check_label_match(custom_op_t *cmd, char *search, int *pos_out)
{
    if (!cmd->label)
        return 0;
    if (my_strcmp(cmd->label, search))
        return 0;
    *pos_out = cmd->position;
    return 1;
}

static int find_label_pos(factory_t *factory, char *label_name)
{
    int i = 0;
    char *clean = clean_label_name(label_name);
    int pos = 0;
    char *search = clean ? clean : label_name;
    int found = 0;

    while (i < factory->nb_command && !found) {
        found = check_label_match(factory->commands[i], search, &pos);
        i++;
    }
    if (clean)
        free(clean);
    return found ? pos : 0;
}

static int parse_value(factory_t *factory, char *param, int current_pos)
{
    int label_pos;
    char *label_name;

    if (param[0] == 'r')
        return str_to_int(param + 1);
    if (param[0] == DIRECT_CHAR && param[1] == LABEL_CHAR) {
        label_name = param + 2;
        label_pos = find_label_pos(factory, label_name);
        return label_pos - current_pos;
    }
    if (param[0] == DIRECT_CHAR)
        return str_to_int(param + 1);
    if (param[0] == LABEL_CHAR) {
        label_name = param + 1;
        label_pos = find_label_pos(factory, label_name);
        return label_pos - current_pos;
    }
    return str_to_int(param);
}

static void write_big_endian(FILE *out, int value, int size)
{
    unsigned char bytes[4];
    int i = size - 1;

    while (i >= 0) {
        bytes[i] = value & 0xFF;
        value >>= 8;
        i--;
    }
    fwrite(bytes, 1, size, out);
}

void write_all_params(FILE *out, factory_t *factory, custom_op_t *cmd)
{
    int i = 0;
    int is_idx = is_index_instruction(cmd->name);
    int value;
    int size;
    int nb_params = 0;

    while (cmd->params && cmd->params[nb_params])
        nb_params++;
    while (i < nb_params) {
        value = parse_value(factory, cmd->params[i], cmd->position);
        size = get_param_size(cmd->params[i], is_idx);
        write_big_endian(out, value, size);
        i++;
    }
}
