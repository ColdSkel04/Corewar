/*
** EPITECH PROJECT, 2026
** parsing.c
** File description:
** File with functions to parse.
*/

#include "../my.h"

static int word_array_len(char **array)
{
    int len = 0;

    for (int i = 0; array[i] != NULL; i++){
        for (int j = 0; array[i][j] != '\0'; j++)
            len++;
        len++;
    }
    return len;
}

char *un_str_to_word_array(char **array)
{
    int len = word_array_len(array);
    char *str = malloc(len + 1);
    int k = 0;

    for (int i = 0; array[i] != NULL; i++){
        for (int j = 0; array[i][j] != '\0'; j++){
            str[k] = array[i][j];
            k++;
        }
        if (!array[i + 1])
            continue;
        str[k] = ' ';
        k++;
    }
    str[len] = '\0';
    return str;
}

static int my_strlen_of_word_in_array(char *str, int start)
{
    int len = 0;

    for (int i = start; str[i] != ' ' && str[i] != '\n' &&
        str[i] != '\t' && str[i] != '\0'; i++)
        len++;
    return len;
}

static int nb_of_words_in_str(char *str)
{
    int nb = 0;

    for (int i = 0; str[i] != '\0'; i++){
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t')
            continue;
        nb++;
        for (int j = i; str[j] != ' ' && str[j] != '\n' &&
            str[j] != '\t' && str[j] != '\0'; j++)
            i++;
    }
    return nb;
}

static int nb_of_words_to(char *str, char c)
{
    int nb = 0;

    for (int i = 0; str[i] != '\0' && str[i] != c; i++){
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t')
            continue;
        nb++;
        for (int j = i; str[j] != ' ' && str[j] != '\n' &&
            str[j] != '\t' && str[j] != '\0' && str[j] != c; j++)
            i++;
    }
    return nb;
}

char **my_str_to_word_array(char *str)
{
    char **word_array = malloc((nb_of_words_in_str(str) + 1) * sizeof(char *));
    int rank = 0;
    int k = 0;

    for (int i = 0; str[i] != '\0'; i++){
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t')
            continue;
        word_array[rank] = malloc(my_strlen_of_word_in_array(str, i) + 1);
        for (; str[i] != ' ' && str[i] != '\n' &&
            str[i] != '\t' && str[i] != '\0'; i++){
            word_array[rank][k] = str[i];
            k++;
        }
        word_array[rank][k] = '\0';
        rank++;
        k = 0;
        i -= 1;
    }
    word_array[rank] = NULL;
    return word_array;
}

char **my_str_to_word_array_until_char(char *str, char c)
{
    char **word_array = malloc((nb_of_words_to(str, c) + 1) * sizeof(char *));
    int rank = 0;
    int k = 0;

    for (int i = 0; str[i] != '\0' && str[i] != c; i++){
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t')
            continue;
        word_array[rank] = malloc(my_strlen_of_word_in_array(str, i) + 1);
        for (; str[i] != ' ' && str[i] != '\n' &&
            str[i] != '\t' && str[i] != '\0' && str[i] != c; i++){
            word_array[rank][k] = str[i];
            k++;
        }
        word_array[rank][k] = '\0';
        rank++;
        k = 0;
        i -= 1;
    }
    word_array[rank] = NULL;
    return word_array;
}
