/*
** EPITECH PROJECT, 2026
** parsing.c
** File description:
** Tests of parsing
*/

#include "../lib/my.h"

Test(example, basic_tests)
{
    cr_assert(is_int("100"));
    cr_assert_str_eq("ls", "ls");
    cr_assert_null(NULL);
}
