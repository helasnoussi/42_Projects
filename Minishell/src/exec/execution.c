/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 01:46:51 by smarceny          #+#    #+#             */
/*   Updated: 2026/01/05 16:04:50 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "libft.h"
#include "pipex.h"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <signal.h>

void	exec_simple_cmd(t_data *cache, char **args)
{
	int		pid;

	if (!args || !args[0])
		return ;
	if (check_if_builtin(args[0]) != IS_NOT_BUILTIN)
		return (exec_builtin(cache, args));
	pid = fork();
	if (pid == -1)
		return ;
	if (pid == 0)
		unique_child_process(cache, args);
	waitpid(pid, &cache->status, 0);
}

void	exec_pipeline_cmd(t_data *cache, char **args)
{
	char	*path;

	if (!args || !args[0])
		return ;
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (check_if_builtin(args[0]) != IS_NOT_BUILTIN)
	{
		exec_builtin(cache, args);
		clean_exit(cache, cache->status);
	}
	path = resolve_path(args[0], cache->envp);
	if (!path)
	{
		display_error_msg(args[0], COMMAND_NOT_FOUND);
		clean_exit(cache, 127);
	}
	execve(path, args, cache->envp);
	free(path);
	clean_exit(cache, 0);
}

void	unique_child_process(t_data *cache, char **args)
{
	char	*path;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	close_cache_fds(cache);
	path = resolve_path(args[0], cache->envp);
	if (!path)
	{
		display_error_msg(args[0], COMMAND_NOT_FOUND);
		clean_exit(cache, 127);
	}
	execve(path, args, cache->envp);
	free(path);
	clean_exit(cache, 0);
}

void	which_exec_case(t_data *cache)
{
	int	pipes;

	if (!cache || !cache->commands || !cache->commands->argv)
		return ;
	if (check_if_pipeline(cache->commands))
	{
		pipes = check_pipe_amount(cache->commands);
		handle_pipeline(cache, cache->commands, pipes, -1);
		wait_for_children(cache);
	}
	else if (check_if_redirection(cache->commands->operator_type))
	{
		redirection_in_parent(cache);
	}
	else
	{
		exec_simple_cmd(cache, cache->commands->argv);
	}
}
