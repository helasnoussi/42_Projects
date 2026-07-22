/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cwd_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/14 14:57:33 by smarceny          #+#    #+#             */
/*   Updated: 2025/11/15 21:21:50 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "minishell.h"
#include "execution.h"
#include "libft.h"

char	*get_the_var(char **envp, char *target_name)
{
	char	*target;
	char	*var_name;
	int		i;

	i = 0;
	while (envp && envp[i])
	{
		var_name = get_var_name(envp[i]);
		if (ft_strcmp(var_name, target_name))
		{
			target = ft_strnstr(envp[i], "=", ft_strlen(envp[i]));
			target++;
			free(var_name);
			return (target);
		}
		free(var_name);
		i++;
	}
	return (NULL);
}

void	add_a_pwd(t_data *cache, char **envp, char *pwd_name)
{
	char	**new;
	int		i;

	new = malloc(sizeof(char *) * (check_arg_amount(envp) + 2));
	if (!new)
		return ;
	i = 0;
	while (envp && envp[i])
	{
		new[i] = envp[i];
		i++;
	}
	new[i++] = ft_strdup(pwd_name);
	new[i] = NULL;
	free(cache->envp);
	cache->envp = new;
}
