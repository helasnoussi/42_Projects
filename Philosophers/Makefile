# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/24 12:11:57 by helsnous          #+#    #+#              #
#    Updated: 2026/01/26 15:19:43 by helsnous         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME := philo
CC := cc
CFLAGS := -Wall -Wextra -Werror
LDFLAGS := -lpthread

SRC := \
	init.c \
	main.c \
	meal.c \
	monitor.c \
	parsing.c \
	status.c \
	sync_utils.c \
	takers_lets.c \
	utils.c \
	mutex_utils.c \
	thread_utils.c \
	eating.c \
	meal_init.c \
	sleep_utils.c

OBJ := $(SRC:.c=.o)

.PHONY: all clean fclean re

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LDFLAGS) -o $@

%.o: %.c philo.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all
