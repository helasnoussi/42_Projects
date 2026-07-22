CC=						cc

CFLAGS=					-Wall -Werror -Wextra -g3 -I./inc -I$(LIB_DIR)inc
LDFLAGS= 				-lreadline -lcurses -lc

SRCS=					main free utils errors banner signals init
EXECUTION_SRCS=			execution exec_utils
LEXER_SRCS=				lexer token_utils token_buffer token_operator token_operator_utils syntax_checker lexer_quotes
PARSER_SRCS=			command_utils parser
PRE_LEXING_SRCS=		expansions pre_lexing expansions_utils
PIPEX_SRCS=				env_utils pipelines redirect_pipe pipelines_utils
BUILTIN_SCRS=			change_directory print_working_directory echo environment exit builtins unset export env_utils export_utils export_declare cwd_utils
REDIRECT_SRCS=			redirect redirect_init redirect_utils heredoc_utils 

SOURCE_DIR=				src/
INC_DIR= 				inc/
OBJ_DIR= 				obj/
LIB_DIR= 				libft/

PARSING_DIR=			$(SOURCE_DIR)parsing/
PRE_LEXING_DIR=			$(PARSING_DIR)/pre_lexing/
LEXER_DIR=				$(PARSING_DIR)lexer/
PARSER_DIR=				$(PARSING_DIR)parser/
PARSING_OBJ_DIR=		$(OBJ_DIR)parsing/

EXECUTION_DIR=			$(SOURCE_DIR)exec/
EXECUTION_OBJ_DIR=		$(OBJ_DIR)exec/
PIPEX_DIR=				$(EXECUTION_DIR)pipex/
PIPEX_OBJ_DIR=			$(EXECUTION_OBJ_DIR)pipex/
BUILTIN_DIR=			$(EXECUTION_DIR)builtin/
BUILTIN_OBJ_DIR=		$(EXECUTION_OBJ_DIR)builtin/
REDIRECT_DIR=			$(EXECUTION_DIR)redirections/
REDIRECT_OBJ_DIR=		$(EXECUTION_OBJ_DIR)redirections/


SOURCES = 				$(addprefix $(SOURCE_DIR), $(addsuffix .c, $(SRCS))) \
						$(addprefix $(LEXER_DIR), $(addsuffix .c, $(LEXER_SRCS))) \
						$(addprefix $(PARSER_DIR), $(addsuffix .c, $(PARSER_SRCS))) \
						$(addprefix $(EXECUTION_DIR), $(addsuffix .c, $(EXECUTION_SRCS))) \
						$(addprefix $(PIPEX_DIR), $(addsuffix .c, $(PIPEX_SRCS))) \
						$(addprefix $(BUILTIN_DIR), $(addsuffix .c, $(BUILTIN_SCRS))) \
						$(addprefix $(REDIRECT_DIR), $(addsuffix .c, $(REDIRECT_SRCS))) \
						$(addprefix $(PRE_LEXER_DIR), $(addsuffix .c, $(PRE_LEXING_SRCS)))

OBJECTS	=				$(addprefix $(OBJ_DIR), $(addsuffix .o, $(SRCS))) \
						$(addprefix $(PARSING_OBJ_DIR), $(addsuffix .o, $(LEXER_SRCS))) \
						$(addprefix $(PARSING_OBJ_DIR), $(addsuffix .o, $(PARSER_SRCS))) \
						$(addprefix $(EXECUTION_OBJ_DIR), $(addsuffix .o, $(EXECUTION_SRCS))) \
						$(addprefix $(PIPEX_OBJ_DIR), $(addsuffix .o, $(PIPEX_SRCS))) \
						$(addprefix $(BUILTIN_OBJ_DIR), $(addsuffix .o, $(BUILTIN_SCRS))) \
						$(addprefix $(REDIRECT_OBJ_DIR), $(addsuffix .o, $(REDIRECT_SRCS))) \
						$(addprefix $(PARSING_OBJ_DIR), $(addsuffix .o, $(PRE_LEXING_SRCS)))


LIB_NAME =				libft
NAME = 					minishell

all: $(OBJ_DIR) $(PARSING_OBJ_DIR) $(EXECUTION_OBJ_DIR) $(REDIRECT_OBJ_DIR) $(PIPEX_OBJ_DIR) $(BUILTIN_OBJ_DIR) $(NAME) $(LIB_DIR)$(LIB_NAME).a

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(PARSING_OBJ_DIR):
	mkdir -p $(PARSING_OBJ_DIR)

$(EXECUTION_OBJ_DIR):
	mkdir -p $(EXECUTION_OBJ_DIR)

$(REDIRECT_OBJ_DIR):
	mkdir -p $(REDIRECT_OBJ_DIR)

$(PIPEX_OBJ_DIR):
	mkdir -p $(PIPEX_OBJ_DIR)

$(BUILTIN_OBJ_DIR):
	mkdir -p $(BUILTIN_OBJ_DIR)

$(LIB_DIR)$(LIB_NAME).a:
	make -C libft 

$(NAME): $(OBJECTS) $(LIB_DIR)$(LIB_NAME).a
	$(CC) $(CFLAGS) -o $(NAME) $(OBJECTS) $(LIB_DIR)$(LIB_NAME).a $(LDFLAGS)

$(OBJ_DIR)%.o: $(SOURCE_DIR)%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(PARSING_OBJ_DIR)%.o: $(LEXER_DIR)%.c | $(PARSING_OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(PARSING_OBJ_DIR)%.o: $(PARSER_DIR)%.c | $(PARSING_OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(PARSING_OBJ_DIR)%.o: $(PRE_LEXING_DIR)%.c | $(PARSING_OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(PIPEX_OBJ_DIR)%.o: $(PIPEX_DIR)%.c | $(PIPEX_OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILTIN_OBJ_DIR)%.o: $(BUILTIN_DIR)%.c | $(BUILTIN_OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(EXECUTION_OBJ_DIR)%.o: $(EXECUTION_DIR)%.c | $(EXECUTION_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(REDIRECT_OBJ_DIR)%.o: $(REDIRECT_DIR)%.c | $(REDIRECT_OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(PARSING_OBJ_DIR)%.o: $(PRE_LEXER_DIR)%.c | $(PARSING_OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)
	make -C libft fclean

re: fclean all

.PHONY: all clean fclean re