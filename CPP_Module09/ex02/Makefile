
Name = PmergeMe
SRCS = main.cpp
OBJS = $(SRCS:.cpp=.o)
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
all: $(Name)
$(Name): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(Name) $(OBJS)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
clean:
	rm -f $(OBJS)
fclean: clean
	rm -f $(Name)
re: fclean all

.PHONY: all clean fclean re