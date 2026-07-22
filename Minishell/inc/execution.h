/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 00:18:43 by smarceny          #+#    #+#             */
/*   Updated: 2026/01/05 16:03:23 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H
# define MAX_PATH_LENGTH 4096
# define TOO_MANY_ARGS "too many arguments"
# define COMMAND_NOT_FOUND "command not found"
# define NO_FILE "No such file or directory"
# include "parsing.h"
# include "minishell.h"

typedef enum e_builtin
{
	IS_NOT_BUILTIN,
	IS_CHANGE_DIR,
	IS_PRINT_CURR_DIR,
	IS_ECHO,
	IS_EXPORT,
	IS_UNSET,
	IS_ENV,
	IS_EXIT
}	t_builtin;

typedef enum e_exec_redirect
{
	NO_REDIRECTION,
	IS_REDIRECT_IN,
	IS_REDIRECT_OUT,
	IS_HERE_DOC,
	IS_APPEND
}	t_exec_redirect;

/*
** Builtins
*/
void		ft_exit(t_data *cache, char **argv);
int			print_working_directory(void);
int			change_directory(t_data *cache, char **argv, char **envp);
int			environment(char **argv, char **envp);
int			echo(char **argv);
int			unset(t_data *cache, char **argv);
int			export(t_data *cache, char **argv);

/*
** Builtins Utils
*/
void		replace_env_var(t_data *cache, char *var);
void		replace_declare(t_data *cache, char *ref);
void		put_env_var(t_data *cache, char *var);
void		add_declare(t_data *cache, char *ref);
void		add_a_pwd(t_data *cache, char **envp, char *pwd_name);
char		**create_export_envp(char **envp);
char		**cpy_2d_array(char **envp);
char		*get_var_name(char *var);
char		*create_exp_line(char *ref);
char		*get_the_var(char **envp, char *target_name);
int			is_valid_var(char *str);
int			is_in_envp(char **envp, char *var);
int			is_in_exp_envp(char **envp, char **exp_envp, char *ref);
int			print_export_vars(char **envp);
int			is_declared(char *exp_envp, char *ref);
int			found_declare(t_data *cache, char *ref);

/*
** Redirections
*/
void		redirection_in_parent(t_data	*cache);
int			redirect_loop(t_cmd *cmds, int heredoc,
				int prev_operator);
int			redirect_output(char *file);
int			redirect_n_append(char *file);
int			redirect_input(char *file);

int			redirect_here_doc(int fd);

int			here_doc(t_data *cache, char *word);
int			read_input(int fd, char *word, t_data *cache);

int			get_all_heredoc(t_data *cache, t_cmd *cmds);

/*
** Redirections Utils
*/
t_cmd		*move_redirect_ptr(t_cmd *cmds);
int			redirect(char *arg, int heredoc, int prev_operator);
int			found_redirection_in_pipe(t_cmd *cmds);
int			found_redirection(t_data *cache, t_cmd *cmds);
int			get_last_doc(t_data *cache, t_cmd *cmds);
int			redirect_in_pipe(char *arg, int prev_operator);
int			check_if_heredoc(t_cmd *cmds);

/*
** Check type of command
*/
int			check_if_pipeline(t_cmd *cmds);
int			check_if_builtin(char *arg);
int			check_arg_amount(char **argv);
int			check_if_redirection(int operator);
int			check_pipe_amount(t_cmd *cmds);
int			check_if_last_cmd(t_cmd *cmds);

/*
**Exec related functions
*/
void		exec_builtin(t_data *cache, char **args);
void		exec_simple_cmd(t_data *cache, char **args);
void		exec_pipeline_cmd(t_data *cache, char **args);

/*
** Exec Utils
*/
t_cmd		*move_cmd_ptr(t_cmd *cmds);
void		handle_pipeline(t_data *cache, t_cmd *cmds,
				int pipes, int saved_fd);
void		wait_for_children(t_data *cache);

void		swap_to_tty(t_data *cache);

void		unique_child_process(t_data *cache, char **args);
void		which_exec_case(t_data *cache);
void		close_fds(int fd[2]);
void		set_loop_values(t_data *cache, int fd[2]);

#endif