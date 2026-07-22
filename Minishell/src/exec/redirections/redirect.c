/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/30 15:16:23 by smarceny          #+#    #+#             */
/*   Updated: 2025/12/18 16:07:13 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <readline/readline.h>
#include "libft.h"
#include "minishell.h"
#include "execution.h"
#include "parsing.h"

int	redirect_output(char *file)
{
	int	fd;

	fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		display_error_msg(file, NO_FILE);
		return (1);
	}
	dup2(fd, STDOUT_FILENO);
	close(fd);
	return (0);
}

int	redirect_n_append(char *file)
{
	int	fd;

	fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd == -1)
	{
		display_error_msg(file, NO_FILE);
		return (1);
	}
	dup2(fd, STDOUT_FILENO);
	close(fd);
	return (0);
}

int	redirect_input(char *file)
{
	int	fd;

	if (!file)
	{
		display_token_msg();
		return (1);
	}
	fd = open(file, O_RDONLY, 0644);
	if (fd == -1)
	{
		display_error_msg(file, NO_FILE);
		return (1);
	}
	dup2(fd, STDIN_FILENO);
	close(fd);
	return (0);
}

int	redirect_here_doc(int fd)
{
	if (fd == -1)
		return (1);
	dup2(fd, STDIN_FILENO);
	close(fd);
	return (0);
}

int	here_doc(t_data *cache, char *word)
{
	int	fd;
	int	last_fd;
	int	res;

	fd = open(".heredoc.tmp", O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd == -1)
		return (-1);
	res = read_input(fd, word, cache);
	if (res == 1)
		display_eof_msg(word);
	else if (res == 130)
	{
		close(fd);
		cache->status = 130;
		return (-2);
	}
	last_fd = open(".heredoc.tmp", O_RDONLY, 0644);
	close(fd);
	if (last_fd == -1)
		return (-1);
	return (last_fd);
}
