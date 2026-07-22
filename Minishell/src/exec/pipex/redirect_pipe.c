/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect_pipe.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 16:17:24 by smarceny          #+#    #+#             */
/*   Updated: 2026/01/05 16:07:38 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include "minishell.h"
#include "execution.h"
#include "libft.h"

static char	*get_filename(int count)
{
	char	*filename;
	char	*itoa_res;

	itoa_res = ft_itoa(count);
	filename = ft_strjoin(".heredoc_", itoa_res);
	filename = ft_strjoin_free(filename, ".tmp");
	free(itoa_res);
	return (filename);
}

static int	here_doc_pipe(t_data *cache, char *word, char *filename)
{
	int	fd;
	int	res;

	fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd == -1)
		return (-1);
	res = read_input(fd, word, cache);
	close(fd);
	if (res == 1)
		display_eof_msg(word);
	else if (res == 130)
	{
		cache->status = 130;
		return (-2);
	}
	return (fd);
}

static int	get_last_doc_in_pipe(t_data	*cache, t_cmd *cmds, int count)
{
	char	*tmp;
	int		prev_operator;
	int		fd;

	fd = -1;
	cmds->filename = get_filename(count);
	tmp = cmds->filename;
	prev_operator = cmds->operator_type;
	cmds = cmds->next;
	while (cmds && check_if_redirection(prev_operator))
	{
		if (prev_operator == HEREDOC)
		{
			if (fd > 0)
				close(fd);
			fd = here_doc_pipe(cache, cmds->argv[0], tmp);
			if (fd == -2)
				break ;
		}
		prev_operator = cmds->operator_type;
		cmds = cmds->next;
	}
	return (fd);
}

int	get_all_heredoc(t_data *cache, t_cmd *cmds)
{
	int	count;

	count = 1;
	while (cmds)
	{
		if (check_if_heredoc(cmds)
			&& get_last_doc_in_pipe(cache, cmds, count) < 0)
		{
			g_sig_status = 0;
			return (1);
		}
		count++;
		cmds = move_cmd_ptr(cmds);
	}
	return (0);
}

int	found_redirection_in_pipe(t_cmd *cmds)
{
	int			res;
	int			prev_operator;

	prev_operator = cmds->operator_type;
	cmds = cmds->next;
	while (check_if_redirection(prev_operator))
	{
		res = redirect_in_pipe(cmds->argv[0], prev_operator);
		if (res)
			break ;
		prev_operator = cmds->operator_type;
		cmds = cmds->next;
	}
	return (res);
}
