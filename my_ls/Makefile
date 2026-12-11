##
## EPITECH PROJECT, 2026
## my_ls
## File description:
## Makefile
##

NAME = my_ls

SRC = main.c \
      options.c \
      display.c \
      display_utils.c \
      sort.c \
      recursive.c

OBJ = $(SRC:.c=.o)

CFLAGS = -Wall -Wextra

all: $(NAME)

$(NAME): $(OBJ)
	clang -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all