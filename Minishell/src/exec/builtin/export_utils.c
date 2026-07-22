/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/10 11:44:07 by smarceny          #+#    #+#             */
/*   Updated: 2026/01/10 13:57:05 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "minishell.h"
#include "execution.h"
#include "libft.h"

int	print_export_vars(char **envp)
{
	int	i;

	i = 0;
	while (envp && envp[i])
	{
		printf("%s", envp[i]);
		i++;
	}
	return (0);
}

void	put_env_var(t_data *cache, char *var)
{
	char	**new_envp;
	int		i;

	i = 0;
	new_envp = malloc(sizeof(char *) * (check_arg_amount(cache->envp) + 2));
	if (!new_envp)
		return ;
	while (cache->envp && cache->envp[i])
	{
		new_envp[i] = cache->envp[i];
		i++;
	}
	new_envp[i++] = ft_strdup(var);
	if (!new_envp[i - 1])
		return ;
	new_envp[i] = NULL;
	free(cache->envp);
	cache->envp = new_envp;
}

int	is_in_envp(char **envp, char *var)
{
	int		i;
	char	*var_name;

	i = 0;
	var_name = get_var_name(var);
	if (!var_name)
		return (-1);
	while (envp && envp[i])
	{
		if (!ft_strncmp(envp[i], var_name, ft_strlen(var_name)))
		{
			free(var_name);
			return (i);
		}
		i++;
	}
	free(var_name);
	return (-1);
}

void	replace_env_var(t_data *cache, char *var)
{
	char	**new_envp;
	int		i;
	int		var_i;

	i = 0;
	var_i = is_in_envp(cache->envp, var);
	new_envp = malloc(sizeof(char *) * (check_arg_amount(cache->envp) + 1));
	if (!new_envp)
		return ;
	while (cache->envp && cache->envp[i])
	{
		if (i == var_i)
		{
			free(cache->envp[i]);
			new_envp[i] = ft_strdup(var);
		}
		else
			new_envp[i] = cache->envp[i];
		i++;
	}
	new_envp[i] = NULL;
	free(cache->envp);
	cache->envp = new_envp;
}

char	*create_exp_line(char *ref)
{
	char	*line;
	char	*var;

	var = get_var_name(ref);
	if (!var)
		return (NULL);
	line = ft_strjoin("declare -x ", var);
	if (!line)
		return (NULL);
	free(var);
	var = ft_strnstr(ref, "=", ft_strlen(ref));
	var++;
	line = ft_strjoin_free(line, "\"");
	if (!line)
		return (NULL);
	line = ft_strjoin_free(line, var);
	if (!line)
		return (NULL);
	line = ft_strjoin_free(line, "\"\n");
	return (line);
}
