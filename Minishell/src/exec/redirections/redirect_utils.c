/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/08 17:16:53 by smarceny          #+#    #+#             */
/*   Updated: 2026/01/05 16:07:30 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "execution.h"

t_cmd	*move_redirect_ptr(t_cmd *cmds)
{
	while (cmds && check_if_redirection(cmds->operator_type))
		cmds = cmds->next;
	return (cmds);
}

int	redirect_in_pipe(char *arg, int prev_operator)
{
	if (prev_operator == REDDIRECTION_IN)
		return (redirect_input(arg));
	if (prev_operator == REDDIRECTION_OUT)
		return (redirect_output(arg));
	if (prev_operator == APPEND)
		return (redirect_n_append(arg));
	if (prev_operator == HEREDOC)
		return (0);
	return (1);
}

int	check_if_redirection(int operator)
{
	if (operator == REDDIRECTION_IN
		|| operator == REDDIRECTION_OUT
		|| operator == APPEND
		|| operator == HEREDOC)
		return (1);
	return (0);
}

int	check_if_heredoc(t_cmd *cmds)
{
	while (check_if_redirection(cmds->operator_type))
	{
		if (cmds->operator_type == HEREDOC)
			return (1);
		cmds = cmds->next;
	}
	return (0);
}

void	close_fds(int fd[2])
{
	if (fd[0] != -1)
		close(fd[0]);
	if (fd[1] != -1)
		close(fd[1]);
}
