NAME        = fractol
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -O3 -Ofast
RM          = rm -f

# @paths
LIBFT_DIR   = ./lib/libft
MLX_DIR     = ./lib/mlx

# LIBRARIES
LIBFT       = $(LIBFT_DIR)/libft.a
MLX         = $(MLX_DIR)/libmlx.a
LIBS        = -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx -lXext -lX11 -lm

# FILES
SRC         = src/main.c \
			src/ft_render.c \
			src/ft_handler.c \
			src/ft_fractol.c \
			src/ft_colors.c \

OBJS        = $(SRC:.c=.o)

# RULES
all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)

# Recursive make for libft
$(LIBFT):
	@make -C $(LIBFT_DIR)

# Recursive make for minilibx
$(MLX):
	@make -C $(MLX_DIR)

%.o: %.c
	$(CC) $(CFLAGS) -I$(LIBFT_DIR) -I$(MLX_DIR) -c $< -o $@

clean:
	@make -C $(LIBFT_DIR) clean
	@make -C $(MLX_DIR) clean
	$(RM) $(OBJS)

fclean: clean
	@make -C $(LIBFT_DIR) fclean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
