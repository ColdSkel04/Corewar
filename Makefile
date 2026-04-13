##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile for my_printf.
##

SRC = lib/parsing/compare.c \
      lib/parsing/files.c \
      lib/parsing/str_of_nb.c \
      lib/parsing/str_to_word_array.c \
      lib/parsing/parse_str.c \
      lib/printing/my_printf.c \
      lib/printing/print_nb.c \
      lib/printing/print_str.c \
      lib/tools/convert.c \
      lib/tools/nb_tools.c \
      lib/tools/str_array.c \
      lib/tools/str_tools.c \
      factory/parsing.c \
      factory/custom_strtowordarray.c \
      factory/param_type.c \
      factory/helpers.c \
      ressource/op.c \
      robot_factory.c \
      lib/bytes/positions.c \
      lib/bytes/utils.c \
      lib/bytes/write_coding_byte.c \
      lib/bytes/write_cor.c \
      lib/bytes/write_opcode.c \
      lib/bytes/write_params.c \
      lib/bytes/endian.c 

TEST_SRC = lib/parsing/compare.c \
      lib/parsing/files.c \
      lib/parsing/str_of_nb.c \
      lib/parsing/str_to_word_array.c \
      lib/parsing/parse_str.c \
      lib/printing/my_printf.c \
      lib/printing/print_nb.c \
      lib/printing/print_str.c \
      lib/tools/convert.c \
      lib/tools/nb_tools.c \
      lib/tools/str_array.c \
      lib/tools/str_tools.c \
      factory/parsing.c \
      tests/test.c

OBJ = $(SRC:.c=.o)

NAME = libmy.a

all: $(NAME)

$(NAME): $(OBJ)
	ar rc $(NAME) $(OBJ)
	epiclang robot_factory.c -L. -lmy -lm -o robot-factory -Wall -Wextra

clean:
	rm -f $(OBJ)
	rm libmy.a

fclean: clean
	rm -f *.o
	rm robot-factory

re:     clean fclean all

tests_run:
	clang $(TEST_SRC) --coverage -lcriterion -o unit_tests -Wall -Wextra
	./unit_tests
	rm unit_tests
	rm *.gcda *.gcno

dclean:
	rm *.gcno
	rm *.gcda
