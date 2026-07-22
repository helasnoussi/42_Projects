# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mapodevi <mapodevi@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/23 10:12:19 by helsnous          #+#    #+#              #
#    Updated: 2026/03/11 13:56:34 by mapodevi         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = cub3D

SRC_DIR = src
OBJ_DIR = obj

SRCS = \
	main.c \
	mlx/init.c \
	mlx/init_utils.c \
	mlx/hooks.c \
	mlx/hooks_move.c \
	mlx/hooks_utils.c \
	render.c \
	render_utils.c \
	ray.c \
	utils.c \
	map.c \
	map_utils.c \
	parse_cub.c \
	map_load.c \
	map_load_utils.c \
	texture.c \
	sprite_load.c \
	sprite_update.c \
	sprite_collect.c \
	sprite_minimap.c \
	direction.c \
	sprite_draw.c \
	doors.c \
	doors_utils.c \
	free_all.c \
	free_all_utils.c \
	parse_cub_utils.c \
	parse_color.c

OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror -O3 -I Includes -I $(MLX_DIR)

MLX_DIR = libs/minilibx-linux
MLX_LIB = -L $(MLX_DIR) -lmlx -lXext -lX11 -lm -lz

all: $(NAME)

$(NAME): $(MLX_DIR)/libmlx.a $(OBJS)
	$(CC) $(OBJS) $(MLX_LIB) -o $(NAME)

$(MLX_DIR)/libmlx.a:
	$(MAKE) -C $(MLX_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR) $(OBJ_DIR)/mlx
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(MAKE) -C $(MLX_DIR) clean
	$(RM) -r $(OBJ_DIR)

fclean: clean
	$(MAKE) -C $(MLX_DIR) clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
