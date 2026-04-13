/*
** EPITECH PROJECT, 2026
** robot_factory.c
** File description:
** factory of robot
*/

#include "lib/my.h"

void free_struct(factory_t *factory)
{
    if (!factory)
        return;
    for (int i = 0; i < factory->nb_command; i++){
        if (!factory->commands[i])
            continue;
        if (factory->commands[i]->params)
            free_array(factory->commands[i]->params);
        if (factory->commands[i]->name)
            free(factory->commands[i]->name);
        if (factory->commands[i]->label)
            free(factory->commands[i]->label);
        free(factory->commands[i]);
    }
    if (factory->commands)
        free(factory->commands);
    if (factory->header)
        free(factory->header);
    free(factory);
}

static factory_t *init_struct(void)
{
    factory_t *factory = malloc(sizeof(factory_t));

    factory->header = malloc(sizeof(header_t));
    factory->commands = malloc(sizeof(custom_op_t *));
    factory->header->magic = COREWAR_EXEC_MAGIC;
    factory->nb_command = 0;
    factory->header->prog_name[0] = '\0';
    factory->header->comment[0] = '\0';
    factory->header->padding[0] = 0;
    factory->header->padding[1] = 0;
    factory->header->padding[2] = 0;
    factory->header->padding2[0] = 0;
    factory->header->padding2[1] = 0;
    factory->header->padding2[2] = 0;
    return factory;
}

static int command_errors(factory_t *factory, char **av)
{
    struct stat st;
    FILE *file;

    if (!av[1] || av[2] || stat(av[1], &st) == -1){
        free_struct(factory);
        return ERROR_VALUE;
    }
    file = fopen(av[1], "r");
    if (!file){
        free_struct(factory);
        return ERROR_VALUE;
    }
    fclose(file);
    return 0;
}

static int help(factory_t *factory, char **av)
{
    if (av[1] && !av[2] && !my_strcmp(av[1], "-h")){
        my_putstr("USAGE\n/robot-factory file_name[.s]\n");
        my_putstr("DESCRIPTION\nfile_name file in assembly language ");
        my_putstr("to be converted into file_name.cor, an executable ");
        my_putstr("in the Virtual Machine.\n");
        free_struct(factory);
        return 1;
    }
    return 0;
}

int main(int ac, char **av)
{
    factory_t *factory = init_struct();
    char *output_filename;

    (void)ac;
    if (help(factory, av))
        return 0;
    if (command_errors(factory, av) == ERROR_VALUE ||
        parsing(factory, av[1]) == ERROR_VALUE)
        return ERROR_VALUE;
    calculate_all_positions(factory);
    output_filename = my_strcat(av[1], ".cor");
    compile_to_cor(factory, output_filename);
    free(output_filename);
    free_struct(factory);
    return 0;
}
