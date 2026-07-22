/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:54:12 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:22:01 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

typedef enum e_node_type
{
	NODE_COMMAND,
	NODE_OPERATOR
}						t_node_type;

typedef enum e_operaor_type
{
	OR,
	AND,
	PIPE,
	PARENTHESIS_OPEN,
	PARENTHESIS_CLOSE,
	REDDIRECTION_IN,
	REDDIRECTION_OUT,
	APPEND,
	HEREDOC,
	UNKNOWN,
	NONE
}						t_operator_type;

typedef union u_node_data
{
	char				**argv;
	t_operator_type		operator_type;
}						t_node_data;

typedef struct s_cmd
{
	char				**argv;
	char				*filename;
	int					read_fd;
	int					write_fd;
	int					input_fd;
	int					output_fd;
	t_operator_type		operator_type;
	struct s_cmd		*next;
}						t_cmd;

typedef enum e_quote_flag
{
	NOT_IN_QUOTES,
	IN_SINGLE_QUOTES,
	IN_DOUBLE_QUOTES
}						t_quote_flag;

typedef enum e_token_type
{
	OPERATOR,
	WORD
}						t_token_type;

typedef struct s_token
{
	char				*content;
	t_token_type		token_type;
	t_operator_type		operator_type;
	struct s_token		*next;
}						t_token;

typedef struct s_data	t_data;

typedef struct s_lexer_data
{
	t_quote_flag		quote_flag;
	int					i;
	t_data				*cache;
}						t_lexer_data;

typedef struct s_expansion_data
{
	int					start;
	int					end;
	int					brace;
	char				*command;
	char				**buffer;
}						t_expansion_data;

/*
** #Lexer related function
*/

int						syntax_checker(t_token *start);
int						is_matching_parenthesis(t_token *start, t_token *end);
int						expand_str(char *command, char **buffer, int start,
							t_data *cache);
char					*pre_lexing(char *command, t_data *cache, int len);
int						push_exit_status(char **buffer, int exit_status);
int						find_in_cpy_envp(char **envp, char *var);
t_token					*token_quote_cleanup(t_token *token_list_head);
int						add_string_to_buffer(char **new_command, char *command,
							int start, int *end);

/*
** get_token_list:
** Split the user input into a linked list of token.
** Each token is either a word or an operator
** Parameters:
**  - *command : the input string provided by the user
**  - len : the lenght to tokenize
**  - cache: structure used to track allocated data for
**           later cleanup
** Return:
**	- pointer to the head of the token list
*/
t_token					*get_token_list(char *command, int len, t_data *cache);
/*
** populate_buffer:
** Appends a character to the buffer and updates the quote flag if needed.
** Parameters:
**  - *quote_flag: pointer to a flag indicating whether we're inside quotes
**  - **buffer: a pointer to the content of the token
**  - c: the character to add to the buffer
** Return: Return -1 if there is a malloc malfunction, otherwise return 0
*/
int						populate_buffer(char c, t_quote_flag *quote_flag,
							char **buffer);
char					*buffer_add(char *buffer, char c);
/*
** flush_buffer_to_token:
** Adds the content of the buffer to a newly created
** token and links it to the token list.
** Parameters:
**  - **current_token: pointer to the current token
**    wich will contain the new one, if the current
**    token is empty, updates it.
**  - **buffer: a pointer to the content of the token
*/
void					flush_buffer_to_token(t_token **current_token,
							char **buffer);

/*
** ##Token utils
*/

t_token					*create_token(char *content, t_token_type token_type);
t_token					*get_previous_token(t_token *start, t_token *next);
int						is_parenthesis(char *buffer);
int						is_content_empty(char *buffer);

/*
** ##Operator token
*/

/*
** handle_operator_token:
** create an operator token with given type and returns the
** length of the operator.
** Parameters:
**  - *command: the string provided by the user
**  - i: the index of the operator in command
**  - **current_token : a pointer to the current token
**  - operator_type: the type of the operator
** Return : length of the operator
**/
int						handle_operator_token(char *command, int i,
							t_token **current_token,
							t_operator_type operator_type);
int						handle_redirection_token(char *command, int i,
							t_token **current_token);
void					create_operator_token(t_token **current_token,
							char *command, int *i, int size);
void					add_operator_token(t_token **current_token,
							char *command, int *i,
							t_operator_type operator_type);
char					*extract_operator(const char *command, int size);
t_operator_type			is_operator(const char *buffer);
int						is_reddirection(char *buffer);

/*
** #Parser related functions
*/
t_cmd					*command_init(void);
void					*get_command(t_token *start);
t_cmd					*get_last_command(t_cmd *command);
t_token					*has_reddirection_or_pipe(t_token *token_head);
char					**get_argv(t_token *start, t_token *end);
char					*extract_variable_name(char *command, int start,
							int end);

#endif