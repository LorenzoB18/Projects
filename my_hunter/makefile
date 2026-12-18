##                                                                                                                                                                                            
## EPITECH PROJECT, 2026                                                                                                                                                                      
## my hunter                                                                                                                                                                                      
## File description:                                                                                                                                                                          
## Makefile                                                                                                                                                                                   
## 

SRC = main.c \
	game.c \
	display.c \
	frame.c \
	event.c \
	init.c \
	window.c \
	sprites.c \
	solider.c \
	destroy.c \
	state.c \
	setup.c \

OBJ = $(SRC:.c=.o)

NAME = my_hunter

CFLAGS = -Wall -Wextra

CSFML = -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio

all: $(NAME)

$(NAME): $(OBJ)
	clang $(OBJ) -o $(NAME) $(CSFML)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
