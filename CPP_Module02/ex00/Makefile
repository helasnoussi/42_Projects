NAME = Fixed
SRCS = main.cpp Fixed.cpp
OBJS = $(SRCS:.cpp=.o)
CC = c++
CFLAGS = -Wall -Wextra -Werror -std=c++98
RM = rm -f
compile: $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)	
all: compile
clean:
	$(RM) $(OBJS)
fclean: clean
	$(RM) $(NAME)
re: fclean all			
.PHONY: all clean fclean re
				