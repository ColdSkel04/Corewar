/*
** EPITECH PROJECT, 2026
** custom ...
** File description:
** custom.c
*/

#include "../lib/my.h"
#include "../ressource/op.h"

static int my_strlen_of_word_in_array(char *str, int start)
{
    int len = 0;

    for (int i = start; str[i] != ' ' && str[i] != '\n' &&
        str[i] != '\t' && str[i] != '\0' && str[i] != SEPARATOR_CHAR; i++)
        len++;
    return len;
}

static int nb_of_words(char *str)
{
    int nb = 0;

    for (int i = 0; str[i] != '\0' && str[i] != COMMENT_CHAR; i++){
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t')
            continue;
        nb++;
        for (int j = i; str[j] != ' ' && str[j] != '\n' &&
            str[j] != '\t' && str[j] != '\0' && str[j] != COMMENT_CHAR &&
            str[j] != SEPARATOR_CHAR; j++)
            i++;
    }
    return nb;
}

char **loop_custom(char **word_array, char *str, int k, int rank)
{
    for (int i = 0; str[i] != '\0' && str[i] != COMMENT_CHAR; i++){
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t' ||
            str[i] == SEPARATOR_CHAR)
            continue;
        word_array[rank] = malloc(my_strlen_of_word_in_array(str, i) + 1);
        for (; str[i] != ' ' && str[i] != '\n' &&
            str[i] != '\t' && str[i] != '\0' && str[i] != COMMENT_CHAR &&
            str[i] != SEPARATOR_CHAR; i++){
            word_array[rank][k] = str[i];
            k++;
        }
        i -= (str[i] == SEPARATOR_CHAR) ? 0 : 1;
        word_array[rank][k] = '\0';
        rank++;
        k = 0;
    }
    word_array[rank] = NULL;
    return word_array;
}

char **custom_str_to_word_array(char *str)
{
    char **word_array = malloc((nb_of_words(str) + 1) * sizeof(char *));
    int rank = 0;
    int k = 0;

    word_array = loop_custom(word_array, str, k, rank);
    return word_array;
}
