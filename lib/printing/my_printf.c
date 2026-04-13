/*
** EPITECH PROJECT, 2025
** mini printf
** File description:
** mini printf
*/

#include "../my.h"

static void w_di(va_list list)
{
    int nb = va_arg(list, int);

    my_putnbr(nb);
}

static void w_u(va_list list)
{
    int nb = va_arg(list, int);

    my_putunsnbr(nb);
}

static void w_c(va_list list)
{
    char c = va_arg(list, int);

    my_putchar(c);
}

static void w_s(va_list list)
{
    char *s = va_arg(list, char *);

    my_putstr(s);
}

void my_putprinted(int *arg, int count)
{
    *arg = count;
}

void w_n(va_list list, int count)
{
    int *arg = va_arg(list, int *);

    my_putprinted(arg, count);
}

void w_f(va_list list)
{
    float nb = va_arg(list, double);

    my_putfloat(nb);
}

void specifier(const char *format, int i, va_list list)
{
    void (*ptfct[])(va_list) = {w_di, w_di, w_u, w_c, w_s, w_f};
    char *flags = "diucsf";

    for (int j = 0; flags[j] != '\0'; j++){
        if (format[i] == flags[j])
            ptfct[j](list);
    }
}

void my_printf(const char *format, ...)
{
    va_list list;

    va_start(list, format);
    for (int i = 0; format[i] != '\0'; i++){
        if (format[i] == '%' && format[i + 1] != '%'){
            specifier(format, i + 1, list);
            i++;
            continue;
        }
        if (format[i] == '%' && format[i + 1] == '%'){
            my_putchar('%');
            i++;
            continue;
        }
        my_putchar(format[i]);
    }
    va_end(list);
}
