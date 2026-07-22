/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipelines.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 02:57:42 by smarceny          #+#    #+#             */
/*   Updated: 2026/01/05 16:08:17 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#include "minishell.h"
#include "execution.h"
#include "libft.h"

static void	handle_pipe(t_data *cache, t_cmd *cmds, int fd[2], int saved_fd)
{
	if (saved_fd != -1)
	{
		dup2(saved_fd, STDIN_FILENO);
		close(saved_fd);
	}
	if (!check_if_last_cmd(cmds))
	{
		dup2(fd[1], STDOUT_FILENO);
		close_fds(fd);
	}
	if (check_if_redirection(cmds->operator_type))
	{
		if (found_redirection_in_pipe(cmds))
			clean_exit(cache, cache->status);
	}
}

static int	heredoc_in_pipe(t_cmd *cmds, int *saved_fd)
{
	int	fd;

	fd = open(cmds->filename, O_RDONLY, 0644);
	if (fd == -1)
		return (1);
	if (*saved_fd != -1)
	{
		close(*saved_fd);
		*saved_fd = -1;
	}
	dup2(fd, STDIN_FILENO);
	close(fd);
	return (0);
}

static int	spawn_child(t_data *cache, t_cmd *cmds, int fd[2], int *saved_fd)
{
	int	pid;

	if (check_if_heredoc(cmds))
	{
		if (heredoc_in_pipe(cmds, saved_fd))
			return (1);
	}
	if (!g_sig_status)
	{
		pid = fork();
		if (pid == -1)
			return (1);
		if (pid == 0)
		{
			close_cache_fds(cache);
			handle_pipe(cache, cmds, fd, *saved_fd);
			exec_pipeline_cmd(cache, cmds->argv);
			clean_exit(cache, 0);
		}
	}
	return (0);
}

void	handle_pipeline(t_data *cache, t_cmd *cmds, int pipes, int saved_fd)
{
	int	i;
	int	fd[2];

	i = -1;
	if (get_all_heredoc(cache, cmds))
		return ;
	while (cmds)
	{
		set_loop_values(cache, fd);
		if (++i < pipes)
			pipe(fd);
		if (spawn_child(cache, cmds, fd, &saved_fd))
		{
			close_fds(fd);
			break ;
		}
		if (saved_fd != -1)
			close(saved_fd);
		saved_fd = fd[0];
		if (!(i >= pipes))
			close(fd[1]);
		swap_to_tty(cache);
		cmds = move_cmd_ptr(cmds);
	}
}

void	wait_for_children(t_data *cache)
{
	int	status;

	while (wait(&status) > 0)
	{
		if (WIFEXITED(status))
			cache->status = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
			cache->status = 128 + WTERMSIG(status);
	}
}
