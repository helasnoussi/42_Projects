/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:45:26 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:22:01 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H
# define _GNU_SOURCE

# include "parsing.h"
# include <signal.h>

extern volatile sig_atomic_t	g_sig_status;

typedef struct s_data
{
	char						*msg;
	char						*user_name;
	char						**envp;
	char						**exp_envp;
	int							v_stdin;
	int							v_stdout;
	int							status;
	t_cmd						*commands;
	t_token						*token_head;
}								t_data;

char							*get_path(char *command, char **envp);

/*
** Free related functions
*/
void							free_token_list(t_token *token_list_head);
void							free_commands(t_cmd *commands);
void							free_2d_array(char **arr);
void							free_cache(t_data *cache, int free_username);

/*
** Fd's related functions
*/
void							close_fds(int fd[2]);
void							close_cache_fds(t_data *cache);

/*
** Parsing related function
*/
t_cmd							*parse(t_data *cache);

/*
** Error messages
*/

void							display_token_msg(void);
void							display_error_msg(char *cmd, char *msg);
void							display_export_msg(char *identifier);
void							display_eof_msg(char *word);

/*
** Utils
*/
char							**lcpy_2d_arr(const char **arr, int len);
char							*ft_strjoin_free(char *s1, char *s2);
void							signal_heredoc(int signum);
void							signal_handler(int signum);
void							initialization(t_data *cache, int argc,
									char **argv, char **envp);
int								ft_strcmp(char *s1, char *s2);
int								hook_event(void);
void							dump(char **str, int words);
void							clean_exit(t_data *cache, int status);
void							print_banner(void);

#endif