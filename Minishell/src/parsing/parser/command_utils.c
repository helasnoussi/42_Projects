/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:52:38 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:05:22 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "parsing.h"
#include <stdlib.h>
#include <unistd.h>

t_token	*has_reddirection_or_pipe(t_token *token_head)
{
	t_token	*current;

	current = token_head;
	while (current)
	{
		if (current->operator_type == PIPE
			|| current->operator_type == REDDIRECTION_IN
			|| current->operator_type == REDDIRECTION_OUT
			|| current->operator_type == APPEND
			|| current->operator_type == HEREDOC)
			return (current);
		current = current->next;
	}
	return (NULL);
}

size_t	get_list_length(t_token *start, t_token *end)
{
	t_token	*current;
	size_t	lenght;

	lenght = 0;
	current = start;
	while (current != end && current != NULL)
	{
		lenght++;
		current = current->next;
	}
	if (current)
		lenght++;
	return (lenght);
}

char	**get_argv(t_token *start, t_token *end)
{
	char	**argv;
	int		i;
	t_token	*current;

	argv = malloc(sizeof(char *) * (get_list_length(start, end) + 1));
	if (!argv)
		return (NULL);
	current = start;
	i = 0;
	while (current != end && current != NULL)
	{
		argv[i] = ft_strdup(current->content);
		if (!argv[i])
		{
			while (i >= 0)
				free(argv[i--]);
			return (free(argv), NULL);
		}
		current = current->next;
		i++;
	}
	argv[i] = 0;
	return (argv);
}

t_cmd	*command_init(void)
{
	t_cmd	*command;

	command = malloc(sizeof(t_cmd));
	if (!command)
		return (NULL);
	command->filename = NULL;
	command->argv = NULL;
	command->read_fd = -1;
	command->write_fd = -1;
	return (command);
}
