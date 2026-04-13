/*
** EPITECH PROJECT, 2026
** helpers.c
** File description:
** Helper functions for parsing
*/

#include "../lib/my.h"
#include "../ressource/op.h"

char *remove_label_char(char *str)
{
    char *label_copy = my_strcpy(str);

    if (label_copy[my_strlen(label_copy) - 1] == LABEL_CHAR)
        label_copy[my_strlen(label_copy) - 1] = '\0';
    return label_copy;
}

void copy_params(factory_t *factory, char **array, bool is_label)
{
    int nb_word = 0;

    while (array[nb_word])
        nb_word++;
    factory->commands[factory->nb_command]->params =
        malloc(sizeof(char *) * (MAX_ARGS_NUMBER + 1));
    factory->commands[factory->nb_command]->params[0] = (1 + is_label < nb_word)
        ? my_strcpy(array[1 + is_label]) : NULL;
    factory->commands[factory->nb_command]->params[1] = (2 + is_label < nb_word)
        ? my_strcpy(array[2 + is_label]) : NULL;
    factory->commands[factory->nb_command]->params[2] = (3 + is_label < nb_word)
        ? my_strcpy(array[3 + is_label]) : NULL;
    factory->commands[factory->nb_command]->params[3] = NULL;
}
