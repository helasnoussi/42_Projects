/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 19:26:19 by smarceny          #+#    #+#             */
/*   Updated: 2025/12/10 19:06:31 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <readline/readline.h>
#include "minishell.h"
#include "libft.h"

static int	is_delimiter(char *line, char *word)
{
	if (ft_strcmp(line, word))
	{
		free(line);
		return (1);
	}
	return (0);
}

int	read_input(int fd, char *word, t_data *cache)
{
	char	*line;
	char	*old_line;
	char	*cpy ;

	rl_event_hook = hook_event;
	signal(SIGINT, &signal_heredoc);
	line = readline("> ");
	if (g_sig_status)
		return (130);
	while (line)
	{
		if (is_delimiter(line, word))
			return (0);
		old_line = line;
		line = pre_lexing(line, cache, ft_strlen(line));
		free(old_line);
		cpy = ft_strjoin(line, "\n");
		ft_putstr_fd(cpy, fd);
		free(line);
		free(cpy);
		line = readline("> ");
		if (g_sig_status)
			return (130);
	}
	return (1);
}
