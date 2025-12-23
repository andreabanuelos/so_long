NAME = so_long
CC = cc
CFLAGS = -Wall -Wextra -Werror -I$(INC_DIR) -I$(MLX_DIR) #-fsanitize=address -g3

MLX_DIR = minilibx-linux
MLX_FLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm -lz

SRC_DIR = src
INC_DIR = includes
LIBFT_DIR = libft
PRINTF_DIR = printf

LIBFT = $(LIBFT_DIR)/libft.a
PRINTF = $(PRINTF_DIR)/libftprintf.a

SRC = src/main.c  \
		src/load_map.c \
		src/load_images.c \
		src/render_map.c \
		src/validate_map.c \
		src/close_game.c \
		src/validate_path.c \
		src/key_hooks.c \
		src/movements.c \
		get_next_line/get_next_line.c \

		
OBJ = $(SRC:.c=.o)

all: $(NAME) 

$(NAME): $(OBJ) $(MLX_DIR)/libmlx.a $(LIBFT) $(PRINTF)
	$(CC) $(CFLAGS) $(OBJ) $(MLX_FLAGS)  $(LIBFT) $(PRINTF) -o $@

$(MLX_DIR)/libmlx.a:
	make -C $(MLX_DIR)

%.o: %.c
	$(CC) $(CFLAGS) -I. -I$(LIBFT_DIR) -I$(PRINTF_DIR) -c $< -o $@

$(LIBFT):
	make -C $(LIBFT_DIR) bonus

$(PRINTF):
	make -C $(PRINTF_DIR)

clean:
	make -C $(LIBFT_DIR) clean
	make -C $(PRINTF_DIR) clean
	rm -f $(OBJ)
	make -C $(MLX_DIR) clean

fclean: clean
	make -C $(LIBFT_DIR) fclean
	make -C $(PRINTF_DIR) fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re