
NAME = BSP
SRCS = main.cpp bsp.cpp Fixed.cpp Point.cpp
OBJS = $(SRCS:.cpp=.o)
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
compile: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJS)
all: compile
clean:
	$(RM) $(OBJS)
fclean: clean
	$(RM) $(NAME)	
re: fclean all		
.PHONY: all clean fclean re
