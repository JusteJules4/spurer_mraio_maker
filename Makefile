##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Compiles the mraio program
##

SRC	=	parsing/get_position_in_tileset.c \
		parsing/level_parsing.c \
		init/init.c \
		src/view_handler.c \
		tiles/tiles_handler.c \
		src/close_game.c \
		src/main.c

OBJ	=	$(SRC:.c=.o)

NAME	=	mraio_maker

all:	$(NAME)

$(NAME):	$(OBJ)
	clang -o $(NAME) $(OBJ) -Iinclude/ -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -lm

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re:	fclean all

.PHONY: all clean fclean re
