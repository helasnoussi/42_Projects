
NAME = span
SRCS = main.cpp Span.cpp
OBJS = $(SRCS:.cpp=.o)
CC = C++
CFLAGS = -Wall -Wextra -Werror -std=c++98
RM = rm -f
all: $(NAME)
$(NAME): $(OBJS)
	$(CXX) $(CFLAGS) -o $@ $^
main.o: main.cpp
	$(CXX) $(CFLAGS) -c $< -o $@
Span.o: Span.cpp
	$(CXX) $(CFLAGS) -c $< -o $@
clean:
	$(RM) $(OBJS) $(NAME).exe
fclean: clean
	$(RM) $(NAME)
re: fclean all

.PHONY: all clean fclean re run
