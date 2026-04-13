/*
** EPITECH PROJECT, 2026
** write_cor.c
** File description:
** Write final .cor file
*/

#include "../my.h"
#include "../../ressource/op.h"

static void write_header(FILE *out, header_t *header, int prog_size)
{
    int magic = my_htonl(COREWAR_EXEC_MAGIC);
    int size = my_htonl(prog_size);

    fwrite(&magic, sizeof(int), 1, out);
    fwrite(header->prog_name, PROG_NAME_LENGTH, 1, out);
    fwrite(header->padding, 4, 1, out);
    fwrite(&size, sizeof(int), 1, out);
    fwrite(header->comment, COMMENT_LENGTH, 1, out);
    fwrite(header->padding2, 4, 1, out);
}

static int calc_prog_size(factory_t *factory)
{
    int i = 0;
    int size = 0;

    while (i < factory->nb_command) {
        size += calc_instr_size(factory->commands[i]);
        i++;
    }
    return size;
}

static void write_instructions(FILE *out, factory_t *factory)
{
    int i = 0;

    while (i < factory->nb_command) {
        if (!factory->commands[i]->name) {
            i++;
            continue;
        }
        write_opcode(out, factory->commands[i]);
        write_coding_byte(out, factory->commands[i]);
        write_all_params(out, factory, factory->commands[i]);
        i++;
    }
}

int compile_to_cor(factory_t *factory, char *output_filename)
{
    FILE *out = fopen(output_filename, "wb");
    int prog_size;

    if (!out)
        return ERROR_VALUE;
    prog_size = calc_prog_size(factory);
    write_header(out, factory->header, prog_size);
    write_instructions(out, factory);
    fclose(out);
    return 0;
}
