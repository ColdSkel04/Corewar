/*
** EPITECH PROJECT, 2025
** my.h
** File description:
** Include the functions of libmy.a.
*/

#include <criterion/criterion.h>
#include <ctype.h>
#include <dirent.h>
#include <fcntl.h>
#include <grp.h>
#include <langinfo.h>
#include <locale.h>
#include <math.h>
#include <ncurses.h>
#include <pwd.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/sysinfo.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <utmp.h>
#include "../ressource/op.h"

#ifndef MI_H
    #define MI_H

    #define ERROR_VALUE 84

typedef struct custom_op_s {
    char *label;
    char *name;
    char **params;
    int code;
    int nb_cycles;
    int position;
} custom_op_t;

typedef struct factory_s {
    int nb_command;
    header_t *header;
    custom_op_t **commands;
} factory_t;

void my_putchar(char c);
void my_putstr(char *str);
void my_putnbr(int nb);
void my_putunsnbr(unsigned int nb);
void my_putfloat(float nb);
void my_printf(const char *format, ...);
int str_to_int(char *str);
char *int_to_str(int nb);
float my_sqrt(float nb);
char *my_strcat(char *str1, char *str2);
char *my_strcpy(char *source);
char **remove_str_from_array(char **array, char *str);
char **append_str_to_array(char **array, char *str);
char **my_str_array_cpy(char **array);
char **my_strtok_array(char *str, char *del);
void free_array(char **array);
int my_strcmp(char *s1, char *s2);
int my_conststrlen(const char *string);
int my_strlen(char *string);
int my_filelen(const char *filename);
int is_int(char *str);
int is_float(char *str);
char *un_str_to_word_array(char **array);
char **my_str_to_word_array(char *str);
char **my_str_to_word_array_until_char(char *str, char c);
char **custom_str_to_word_array(char *str);
int nb_char_in_str(char *str, char c);
int is_str_empty(char *str);
int parsing(factory_t *factory, char *filename);
void free_struct(factory_t *factory);
int is_reg(char *str);
int is_dir(char *str);
int is_indir(char *str);
int count_params(char **params);
void calculate_all_positions(factory_t *factory);
void write_opcode(FILE *out, custom_op_t *cmd);
void write_coding_byte(FILE *out, custom_op_t *cmd);
void write_all_params(FILE *out, factory_t *factory, custom_op_t *cmd);
int compile_to_cor(factory_t *factory, char *output_filename);
int calc_instr_size(custom_op_t *cmd);
char *remove_label_char(char *str);
void copy_params(factory_t *factory, char **array, bool is_label);
unsigned int my_htonl(unsigned int value);

#endif
