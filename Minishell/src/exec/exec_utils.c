/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 00:49:19 by smarceny          #+#    #+#             */
/*   Updated: 2025/12/15 17:37:11 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <sys/wait.h>
#include "parsing.h"
#include "libft.h"
#include "execution.h"

int	check_if_last_cmd(t_cmd *cmds)
{
	while (cmds)
	{
		if (cmds->operator_type == PIPE)
			return (0);
		cmds = cmds->next;
	}
	if (!cmds || cmds->operator_type == NONE)
		return (1);
	return (0);
}

int	check_if_pipeline(t_cmd *cmds)
{
	while (cmds)
	{
		if (cmds->operator_type == PIPE)
			return (1);
		cmds = cmds->next;
	}
	return (0);
}

int	check_pipe_amount(t_cmd *cmds)
{
	int	count;

	count = 0;
	while (cmds)
	{
		if (cmds->operator_type == PIPE)
			count++;
		cmds = cmds->next;
	}
	return (count);
}

t_cmd	*move_cmd_ptr(t_cmd *cmds)
{
	if (!cmds)
		return (NULL);
	if (cmds->operator_type != PIPE)
	{
		while (cmds && cmds->operator_type != PIPE)
			cmds = cmds->next;
		if (cmds)
			cmds = cmds->next;
	}
	else
		cmds = cmds->next;
	return (cmds);
}

void	swap_to_tty(t_data *cache)
{
	if (cache->v_stdin != -1)
	{
		dup2(cache->v_stdin, STDIN_FILENO);
		close(cache->v_stdin);
	}
	if (cache->v_stdout != -1)
	{
		dup2(cache->v_stdout, STDOUT_FILENO);
		close(cache->v_stdout);
	}
	cache->v_stdin = -1;
	cache->v_stdout = -1;
}
