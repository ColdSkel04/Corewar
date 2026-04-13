/*
** EPITECH PROJECT, 2026
** str_array.c
** File description:
** change array of str
*/

#include "../my.h"

char **append_str_to_array(char **array, char *str)
{
    int len = 0;
    char **new_array = NULL;

    while (array[len])
        len++;
    new_array = malloc(sizeof(char *) * (len + 2));
    for (int i = 0; array[i] != NULL; i++){
        new_array[i] = my_strcpy(array[i]);
        free(array[i]);
    }
    new_array[len] = my_strcpy(str);
    new_array[len + 1] = NULL;
    free(array);
    return new_array;
}

char **remove_str_from_array(char **array, char *str)
{
    int j = 0;
    int len = 0;
    char **new_array = NULL;

    while (array[len])
        len++;
    new_array = malloc(sizeof(char *) * (len));
    for (int i = 0; array[i] != NULL; i++){
        if (!my_strcmp(array[i], str)){
            free(array[i]);
            continue;
        }
        new_array[j] = my_strcpy(array[i]);
        j++;
        free(array[i]);
    }
    new_array[j] = NULL;
    free(array);
    return new_array;
}

char **my_str_array_cpy(char **array)
{
    char **copy = NULL;
    int len = 0;

    while (array[len])
        len++;
    copy = malloc(sizeof(char *) * (len + 1));
    for (int i = 0; array[i] != NULL; i++)
        copy[i] = my_strcpy(array[i]);
    copy[len] = NULL;
    return copy;
}

static int is_del(char *str, int i, char *del)
{
    int j = 0;

    for (; del[j] != '\0' && str[i + j] == del[j]; j++);
    return del[j] == '\0';
}

static int tok_len(char *str, int start, char *del)
{
    int len = 0;

    for (int i = start; str[i] != '\0'; i++) {
        if (is_del(str, i, del))
            break;
        len++;
    }
    return len;
}

static int count_tokens(char *str, char *del)
{
    int count = 1;
    int del_len = my_strlen(del);

    for (int i = 0; str[i] != '\0'; i++) {
        if (is_del(str, i, del)) {
            count++;
            i += del_len - 1;
        }
    }
    return count;
}

static char *get_token(char *str, int start, int len)
{
    char *tok = NULL;

    while (len > 0 && str[start] == ' ') {
        start++;
        len--;
    }
    while (len > 0 && str[start + len - 1] == ' ')
        len--;
    tok = malloc(len + 1);
    for (int i = 0; i < len; i++)
        tok[i] = str[start + i];
    tok[len] = '\0';
    return tok;
}

char **my_strtok_array(char *str, char *del)
{
    int del_len = my_strlen(del);
    char **result = malloc((count_tokens(str, del) + 1) * sizeof(char *));
    int rank = 0;
    int i = 0;
    int len = 0;

    while (str[i] != '\0') {
        len = tok_len(str, i, del);
        result[rank] = get_token(str, i, len);
        rank++;
        i += len + del_len;
    }
    result[rank] = NULL;
    return result;
}

void free_array(char **array)
{
    for (int i = 0; array[i] != NULL; i++)
        free(array[i]);
    free(array);
}
