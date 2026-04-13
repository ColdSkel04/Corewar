/*
** EPITECH PROJECT, 2026
** parsing.c
** File description:
** parse the files
*/

#include "../lib/my.h"
#include "../ressource/op.h"

static int free_after_error(FILE *file, factory_t *factory,
    char **array, char *line)
{
    if (array)
        free_array(array);
    if (line)
        free(line);
    fclose(file);
    free_struct(factory);
    return ERROR_VALUE;
}

static void get_quote(factory_t *factory, char *line, bool is_name)
{
    int len = 0;
    int quote = 0;
    int save = 0;
    int i = 0;

    for (i = 0; line[i] != '\0' && quote <= 1; i++){
        save = (line[i] == '"' && save == 0) ? i + 1 : save;
        len += (quote == 1) ? 1 : 0;
        quote += (line[i] == '"') ? 1 : 0;
    }
    for (i = save; line[i] != '\0' && line[i] != '"'; i++){
        if (is_name)
            factory->header->prog_name[i - save] = line[i];
        else
            factory->header->comment[i - save] = line[i];
    }
    if (is_name)
        factory->header->prog_name[i - save] = '\0';
    else
        factory->header->comment[i - save] = '\0';
}

static int params_errors(factory_t *factory, char **array, int i, bool label)
{
    int len = (label) ? -2 : -1;

    for (int j = 0; array[j]; j++)
        len++;
    if (len != op_tab[i].nbr_args)
        return ERROR_VALUE;
    if (len >= 1 && ((is_reg(array[1 + label]) && !(op_tab[i].type[0] & T_REG))
            || (is_dir(array[1 + label]) && !(op_tab[i].type[0] & T_DIR)) ||
            (is_indir(array[1 + label]) && !(op_tab[i].type[0] & T_IND))))
        return ERROR_VALUE;
    if (len >= 2 && ((is_reg(array[2 + label]) && !(op_tab[i].type[1] & T_REG))
            || (is_dir(array[2 + label]) && !(op_tab[i].type[1] & T_DIR)) ||
            (is_indir(array[2 + label]) && !(op_tab[i].type[1] & T_IND))))
        return ERROR_VALUE;
    if (len >= 3 && ((is_reg(array[3 + label]) && !(op_tab[i].type[2] & T_REG))
            || (is_dir(array[3 + label]) && !(op_tab[i].type[2] & T_DIR)) ||
            (is_indir(array[3 + label]) && !(op_tab[i].type[2] & T_IND))))
        return ERROR_VALUE;
    return 0;
}

static int get_label(factory_t *factory, char **array, bool is_label)
{
    if (array[0][my_strlen(array[0]) - 1] == LABEL_CHAR && !array[1]){
        factory->commands[factory->nb_command]->name = NULL;
        factory->commands[factory->nb_command]->params = NULL;
        factory->commands[factory->nb_command]->code = 0;
        factory->commands[factory->nb_command]->nb_cycles = 0;
        factory->commands[factory->nb_command]->label =
            remove_label_char(array[0]);
        factory->nb_command += 1;
        return 1;
    }
    if (is_label)
        factory->commands[factory->nb_command]->label =
            remove_label_char(array[0]);
    else
        factory->commands[factory->nb_command]->label = NULL;
    return 0;
}

static int commands_errors(factory_t *factory, char **array)
{
    bool is_label = (array[0][my_strlen(array[0]) - 1] ==
        LABEL_CHAR && array[1]) ? TRUE : FALSE;

    if (!my_strcmp(array[0], NAME_CMD_STRING) ||
        !my_strcmp(array[0], COMMENT_CMD_STRING) ||
        array[0][my_strlen(array[0]) - 1] == LABEL_CHAR && !array[1])
        return 0;
    for (int i = 0; i <= 15; i++){
        if (my_strcmp(array[is_label], op_tab[i].mnemonique))
            continue;
        if (params_errors(factory, array, i, is_label) == ERROR_VALUE)
            return ERROR_VALUE;
        break;
    }
    return 0;
}

int parsing_errors(FILE *file, factory_t *factory, char **array, char *line)
{
    if (is_str_empty(line) || !array || !array[0] ||
        array[0][0] == COMMENT_CHAR)
        return 0;
    if (!my_strcmp(array[0], COMMENT_CMD_STRING) &&
        (factory->header->comment[0] != '\0' ||
            factory->header->prog_name[0] == '\0' ||
            nb_char_in_str(line, '"') != 2))
        return free_after_error(file, factory, array, line);
    if (!my_strcmp(array[0], NAME_CMD_STRING) &&
        (nb_char_in_str(line, '"') != 2 ||
            factory->header->prog_name[0] != '\0'))
        return free_after_error(file, factory, array, line);
    if (commands_errors(factory, array) == ERROR_VALUE)
        return free_after_error(file, factory, array, line);
    else
        return 0;
}

void get_command(factory_t *factory, char **array)
{
    bool is_label = (array[0][my_strlen(array[0]) - 1] ==
        LABEL_CHAR && array[1]) ? TRUE : FALSE;

    factory->commands = realloc(factory->commands,
        sizeof(custom_op_t *) * (factory->nb_command + 1));
    factory->commands[factory->nb_command] = malloc(sizeof(custom_op_t));
    factory->commands[factory->nb_command]->params = NULL;
    if (get_label(factory, array, is_label))
        return;
    factory->commands[factory->nb_command]->name =
        my_strcpy(array[is_label]);
    for (int i = 0; i <= 15; i++){
        if (!my_strcmp(array[is_label], op_tab[i].mnemonique)){
            factory->commands[factory->nb_command]->code = op_tab[i].code;
            factory->commands[factory->nb_command]->nb_cycles =
                op_tab[i].nbr_cycles;
            copy_params(factory, array, is_label);
        }
    }
    factory->nb_command += 1;
}

void assign_var(factory_t *factory, char **array, char *line)
{
    if (!array || !line || !array[0])
        return;
    if (!my_strcmp(array[0], NAME_CMD_STRING))
        return get_quote(factory, line, 1);
    if (!my_strcmp(array[0], COMMENT_CMD_STRING))
        return get_quote(factory, line, 0);
    get_command(factory, array);
}

int parsing(factory_t *factory, char *filename)
{
    char *line = NULL;
    char **array = NULL;
    size_t len = 0;
    FILE *file = fopen(filename, "r");

    while (getline(&line, &len, file) != -1){
        array = custom_str_to_word_array(line);
        if (parsing_errors(file, factory, array, line) == ERROR_VALUE)
            return ERROR_VALUE;
        assign_var(factory, array, line);
        free_array(array);
    }
    if (line)
        free(line);
    fclose(file);
    return 0;
}
