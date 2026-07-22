Name = replace_file
SRCS = main.cpp replace_file.cpp
OBJS = $(SRCS:.cpp=.o)
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
RM = rm -f
all: $(Name)
$(Name): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^
clean:
	$(RM) $(OBJS)
fclean: clean
	$(RM) $(Name)
re: fclean all
.PHONY: all clean fclean re
