NAME = fractol
CC = cc
CFLAGS = -Wall -Werror -Wextra 
RM = rm -rf

SRC =		main.c \
			utils.c \
			error.c \
			events.c \
			init.c \
			math_utils.c \
			render.c \

OBJ = $(SRC:.c=.o)
MLX_DIR = ./mlx/minilibx-linux
INCLUDE = fractol.h Makefile

all:
	@$(MAKE) -C $(MLX_DIR) --no-print-directory
	@$(MAKE) $(NAME) --no-print-directory

$(NAME): $(OBJ) $(INCLUDE)
	$(CC) $(OBJ) -L$(MLX_DIR) -I$(MLX_DIR) -lmlx -lX11 -lXext -lm -o $(NAME)

%.o: %.c $(INCLUDE)
	$(CC) $(CFLAGS) -I$(MLX_DIR) -c $< -o $@

clean:
	$(RM) $(OBJ)
	@make clean -C $(MLX_DIR)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
