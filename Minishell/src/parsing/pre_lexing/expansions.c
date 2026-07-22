/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansions.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:53:15 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/09 17:53:23 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parsing.h"
#include "libft.h"
#include <ctype.h>
#include <stdio.h>

static int	is_variable(const char *buffer, int *brace)
{
	int	i;

	*brace = 0;
	i = 1;
	if (buffer[0] != '$')
		return (0);
	if (buffer[1] && buffer[1] == '}')
		return (1);
	if (buffer[1] && buffer[1] == '{')
		*brace = i++;
	if (*brace && buffer[2] && ft_isdigit(buffer[2]))
		return (-1);
	if (*brace == 1 && buffer[2] == '}')
		return (-1);
	if (buffer[i] == '?' && (*brace == 1 && buffer[i + 1] != '}'))
		return (-1);
	if (buffer[i] == '?')
		return (i);
	while (buffer[i] && buffer[i] != '"' && buffer[i] != 39)
		i++;
	if (buffer[i] == '}' && *brace == 1)
		*brace += 1;
	if (*brace == 2 || *brace == 0)
		return (i - 1);
	return (-1);
}

static int	push_var_to_buffer(char **envp, int index, char **buffer)
{
	int	i;

	i = 0;
	if (!envp[index])
		return (-1);
	while (envp[index][i] && envp[index][i] != '=')
		i++;
	i++;
	while (envp[index][i])
	{
		*buffer = buffer_add(*buffer, envp[index][i]);
		if (!*buffer)
			return (-2);
		i++;
	}
	return (0);
}

int	handle_variable_expansion(char *var_name,
		t_expansion_data *expansion_data, t_data *cache)
{
	int	envp_index;

	if (ft_strcmp(var_name, "?"))
		return (free(var_name),
			push_exit_status(expansion_data->buffer, cache->status));
	if (ft_strcmp(var_name, ""))
	{
		*expansion_data->buffer = buffer_add(*expansion_data->buffer, '$');
		if (!(*expansion_data->buffer))
			return (-2);
		return (free(var_name), 1);
	}
	envp_index = find_in_cpy_envp(cache->envp, var_name);
	if (envp_index < 0)
		return (free(var_name), 0);
	else
		if (push_var_to_buffer(cache->envp, envp_index,
				expansion_data->buffer) < 0)
			return (free(var_name), -1);
	free(var_name);
	return (0);
}

int	extract_and_push(t_data *cache, t_expansion_data *expansion_data)
{
	char	*var_name;

	expansion_data->end += expansion_data->start;
	var_name = extract_variable_name(expansion_data->command,
			expansion_data->start, expansion_data->end);
	if (!var_name)
		return (-2);
	if (handle_variable_expansion(var_name, expansion_data, cache) < 0)
		return (-2);
	return (1);
}

int	expand_str(char *command, char **buffer, int start, t_data *cache)
{
	t_expansion_data	expansion_data;

	expansion_data.end = is_variable(&command[start], &(expansion_data.brace));
	expansion_data.command = command;
	expansion_data.buffer = buffer;
	expansion_data.start = start;
	if (expansion_data.end < 0)
		return (write(2, "minishell: bad substitution\n", 29), -1);
	else
	{
		if (command[start + 1] == '"' || command[start + 1] == 39)
			return (start + 2);
		if (isdigit(command[start + 1]))
			return (start + 2);
		if (extract_and_push(cache, &expansion_data) < 0)
			return (-1);
	}
	if (expansion_data.brace)
		return (expansion_data.end + 2);
	return (expansion_data.end + 1);
}
