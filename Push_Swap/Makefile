NAME        = push_swap

SRC_DIR     = SRC
OBJ_DIR     = obj
INC			= inc

LIBFT       = ./libft/libft.a
LIBFTPRINTF = ./libftprintf/libftprintf.a

CC          = gcc
CFLAGS      = -Wall -Wextra -Werror -no-pie -Iinc -I./libft -I./libftprintf -g3

# Tous les fichiers .c présents dans SRC/
SRCS = \
	stack_init.c \
	split.c \
	stack_utils.c \
	errors.c \
	initialisation_a_to_b.c \
	initialisation_b_to_a.c \
	push_swap.c \
	push.c \
	reverse_rot.c \
	rotate.c \
	sort_stacks.c \
	sort_three.c \
	swap.c \
	min_utils.c \
	memory.c \
	input.c \
	print_utils.c

# Ajoute SRC/ devant chaque .c → pour les chemins complets
SRC_FILES = $(addprefix $(SRC_DIR)/, $(SRCS))

# Génère les fichiers objets correspondants dans obj/
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC_FILES))

# Compilation principale
all: $(NAME)

$(NAME): $(OBJS) $(LIBFT) $(LIBFTPRINTF)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(LIBFTPRINTF) -o $(NAME)

# Compilation des fichiers .c en .o dans obj/
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

# Librairies
$(LIBFT):
	@make -C ./libft

$(LIBFTPRINTF):
	@make -C ./libftprintf

# TESTING
CHECKER = ./checker_linux
ARGS = 4 67 3 87 23

check: push_swap
	@echo "Test avec arguments: $(ARGS)"
	@./push_swap $(ARGS) | $(CHECKER) $(ARGS)

# Nettoyage
clean:
	@rm -rf $(OBJ_DIR)
	@make clean -C ./libft
	@make clean -C ./libftprintf

fclean: clean
	@rm -f $(NAME)
	@rm -f $(LIBFT)
	@rm -f $(LIBFTPRINTF)

re: fclean all

.PHONY: all clean fclean re
