/*
** EPITECH PROJECT, 2026
** str.c
** File description:
** change str
*/

#include "../my.h"

char *my_strcat(char *str1, char *str2)
{
    char *str3 = malloc(my_strlen(str1) + my_strlen(str2) + 1);
    int i = 0;

    while (str1[i] != '\0'){
        str3[i] = str1[i];
        i++;
    }
    for (int j = 0; str2[j] != '\0'; j++){
        str3[i] = str2[j];
        i++;
    }
    str3[i] = '\0';
    return str3;
}

char *my_strcpy(char *source)
{
    int i = 0;
    char *target = malloc(my_strlen(source) + 1);

    for (i = 0; source[i] != '\0'; i++)
        target[i] = source[i];
    target[i] = '\0';
    return target;
}
