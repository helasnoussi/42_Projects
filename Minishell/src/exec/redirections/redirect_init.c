/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_init.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 15:09:55 by smarceny          #+#    #+#             */
/*   Updated: 2025/12/15 17:17:20 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include "minishell.h"
#include "execution.h"
#include "parsing.h"
#include "libft.h"

int	redirect(char *arg, int heredoc, int prev_operator)
{
	if (prev_operator == REDDIRECTION_IN)
		return (redirect_input(arg));
	if (prev_operator == REDDIRECTION_OUT)
		return (redirect_output(arg));
	if (prev_operator == APPEND)
		return (redirect_n_append(arg));
	if (prev_operator == HEREDOC)
		return (redirect_here_doc(heredoc));
	return (1);
}

int	redirect_loop(t_cmd *cmds, int heredoc, int prev_operator)
{
	int	is_success;

	while (check_if_redirection(prev_operator))
	{
		is_success = redirect(cmds->argv[0], heredoc, prev_operator);
		if (is_success)
			break ;
		prev_operator = cmds->operator_type;
		cmds = cmds->next;
	}
	return (is_success);
}

int	get_last_doc(t_data *cache, t_cmd *cmds)
{
	int	prev_operator;
	int	fd;

	fd = -1;
	prev_operator = cmds->operator_type;
	cmds = cmds->next;
	while (cmds && check_if_redirection(prev_operator))
	{
		if (prev_operator == HEREDOC)
		{
			if (fd > 0)
				close(fd);
			fd = here_doc(cache, cmds->argv[0]);
			if (fd == -2)
				break ;
		}
		prev_operator = cmds->operator_type;
		cmds = cmds->next;
	}
	return (fd);
}

int	found_redirection(t_data *cache, t_cmd *cmds)
{
	int			res;
	int			prev_operator;
	int			heredoc;

	heredoc = get_last_doc(cache, cache->commands);
	if (heredoc == -2)
		return (1);
	prev_operator = cmds->operator_type;
	cmds = cmds->next;
	res = redirect_loop(cmds, heredoc, prev_operator);
	if (heredoc > 0)
		close(heredoc);
	return (res);
}

void	redirection_in_parent(t_data *cache)
{
	cache->v_stdin = dup(STDIN_FILENO);
	cache->v_stdout = dup(STDOUT_FILENO);
	if (found_redirection(cache, cache->commands))
	{
		if (!g_sig_status)
			cache->status = 1;
		g_sig_status = 0;
		swap_to_tty(cache);
		return ;
	}
	exec_simple_cmd(cache, cache->commands->argv);
	swap_to_tty(cache);
}
