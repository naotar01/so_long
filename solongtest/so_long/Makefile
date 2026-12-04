NAME     = so_long
SRCS_DIR = srcs
INCLUDE  = includes
MLX_DIR  = ./mlx
MLX_A    = $(MLX_DIR)/libmlx.a

SRCS = $(SRCS_DIR)/main.c \
	$(SRCS_DIR)/init_game.c \
	$(SRCS_DIR)/parse_file.c \
	$(SRCS_DIR)/check_map.c \
	$(SRCS_DIR)/render.c \
	$(SRCS_DIR)/map.c \
	$(SRCS_DIR)/utils.c \
	$(SRCS_DIR)/controls.c \
	$(SRCS_DIR)/exit_game.c \
	$(SRCS_DIR)/get_next_line.c \
	$(SRCS_DIR)/get_next_line_utils.c \
	$(SRCS_DIR)/ft_split.c \
	$(SRCS_DIR)/libft.c \
	$(SRCS_DIR)/enemies.c \
	$(SRCS_DIR)/valid_path.c \
	$(SRCS_DIR)/end_screen.c

OBJS   = $(SRCS:.c=.o)
CC     = cc
CFLAGS = -Wall -Wextra -Werror -g3 -std=gnu17 -I$(INCLUDE) -I$(MLX_DIR)
LDFLAGS = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

all: $(NAME)

$(MLX_A):
	make -C $(MLX_DIR)

$(NAME): $(MLX_A) $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $(NAME)

$(SRCS_DIR)/%.o: $(SRCS_DIR)/%.c $(INCLUDE)/so_long.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
	make clean -C $(MLX_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re