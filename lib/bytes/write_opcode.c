/*
** EPITECH PROJECT, 2026
** write_opcode.c
** File description:
** Write opcode byte
*/

#include "../my.h"
#include "../../ressource/op.h"

void write_opcode(FILE *out, custom_op_t *cmd)
{
    unsigned char opcode = (unsigned char)cmd->code;

    fwrite(&opcode, 1, 1, out);
}
