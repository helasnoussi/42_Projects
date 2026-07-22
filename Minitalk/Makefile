# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/01 18:00:25 by helsnous          #+#    #+#              #
#    Updated: 2025/08/07 16:39:17 by helsnous         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# ========== PROJECT NAME ==========
NAME = minitalk

# ========= EXECUTABLES ===========
CLIENT = client
SERVER = server

CLIENT_BONUS = client_bonus
SERVER_BONUS = server_bonus

# ========= DIRECTORIES ===========
SRC_DIR = src
INC_DIR = inc
LIBFT_DIR = libft
PRINTF_DIR = libftprintf

# ========= SOURCE FILES ==========
SRC_CLIENT = $(SRC_DIR)/client.c
SRC_SERVER = $(SRC_DIR)/server.c
SRC_CLIENT_BONUS = $(SRC_DIR)/client_bonus.c
SRC_SERVER_BONUS = $(SRC_DIR)/server_bonus.c

# ========= INCLUDES ==============
INCLUDES = -I$(INC_DIR) -I$(LIBFT_DIR) -I$(PRINTF_DIR)

# ========= LIBRARIES =============
LIBFT = $(LIBFT_DIR)/libft.a
PRINTF = $(PRINTF_DIR)/libftprintf.a
LIBS = $(LIBFT) $(PRINTF)

# ======== COMPILATION ============
CC = gcc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

# ========= RULES ================

all: $(LIBS) $(CLIENT) $(SERVER)

bonus: $(LIBS) $(CLIENT_BONUS) $(SERVER_BONUS)

$(CLIENT): $(SRC_CLIENT)
	$(CC) $(CFLAGS) $(SRC_CLIENT) $(LIBS) $(INCLUDES) -o $@

$(SERVER): $(SRC_SERVER)
	$(CC) $(CFLAGS) $(SRC_SERVER) $(LIBS) $(INCLUDES) -o $@

$(CLIENT_BONUS): $(SRC_CLIENT_BONUS)
	$(CC) $(CFLAGS) $(SRC_CLIENT_BONUS) $(LIBS) $(INCLUDES) -o $@

$(SERVER_BONUS): $(SRC_SERVER_BONUS)
	$(CC) $(CFLAGS) $(SRC_SERVER_BONUS) $(LIBS) $(INCLUDES) -o $@

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(PRINTF):
	$(MAKE) -C $(PRINTF_DIR)

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(PRINTF_DIR) clean
	@echo "Nothing else to clean (no object files used here)"

fclean: clean
	$(RM) $(CLIENT) $(SERVER) $(CLIENT_BONUS) $(SERVER_BONUS)
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(PRINTF_DIR) fclean

re: fclean all

.PHONY: all bonus clean fclean re
