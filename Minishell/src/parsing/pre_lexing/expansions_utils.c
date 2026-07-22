/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansions_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:53:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:05:22 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "minishell.h"
#include "parsing.h"
#include <stdlib.h>

char	*extract_variable_name(char *command, int start, int end)
{
	int		i;
	char	*result;

	i = start;
	result = malloc(sizeof(char));
	if (!result)
		return (NULL);
	*result = 0;
	if (command[i] == '$')
		i++;
	if (command[i] == '{')
		i++;
	while (i <= end)
	{
		result = buffer_add(result, command[i]);
		if (!result)
			return (NULL);
		i++;
	}
	return (result);
}

int	find_in_cpy_envp(char **envp, char *var)
{
	int		i;
	char	**envp_var_name;

	i = 0;
	if (!envp || !(*envp))
		return (-2);
	while (envp && envp[i])
	{
		envp_var_name = ft_split(envp[i], '=');
		if (!envp_var_name)
			return (-2);
		if (ft_strlen(*envp_var_name) == ft_strlen(var))
			if (envp[i] && !ft_strncmp(*envp_var_name, var, ft_strlen(var)))
				return (free_2d_array(envp_var_name), i);
		i++;
		free_2d_array(envp_var_name);
	}
	return (-1);
}

int	push_exit_status(char **buffer, int exit_status)
{
	char	*str_exit;
	int		len;
	int		i;

	i = 0;
	if (exit_status > 255)
		exit_status = WEXITSTATUS(exit_status);
	str_exit = ft_itoa(exit_status);
	if (!str_exit)
		return (-1);
	len = ft_strlen(str_exit);
	while (i < len)
	{
		*buffer = buffer_add(*buffer, str_exit[i]);
		if (!buffer)
			return (-1);
		i++;
	}
	free(str_exit);
	return (1);
}

int	add_string_to_buffer(char **new_command, char *command, int start, int *end)
{
	while (start < *end + 1)
	{
		*new_command = buffer_add(*new_command, command[start]);
		if (!*new_command)
			return (-1);
		start++;
	}
	*end += 1;
	return (0);
}
