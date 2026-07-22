# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/05/21 10:00:31 by helsnous          #+#    #+#              #
#    Updated: 2025/05/22 12:08:43 by helsnous         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

SRC			= ft_printf.c ft_format.c ft_putchar.c ft_putstr.c \
			ft_putnbr_unsigned.c ft_putnbr.c ft_puthexa.c ft_putptr.c
			
OBJ			= $(SRC:.c=.o)

NAME		= libftprintf.a

AR			= ar -rcs

CFLAGS		= -Wall -Wextra -Werror

CC			= cc

all: $(NAME)

$(NAME):$(OBJ)
	ar -rcs $(NAME) $(OBJ)

clean:
	rm -f $(OBJ) 

fclean: clean
	rm -f $(NAME)
	
.c .o:
	${CC} ${CFLAGS} -c $< -I$(INC)

re: fclean all

.PHONY: all clean fclean re 