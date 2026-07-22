/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 21:22:11 by smarceny          #+#    #+#             */
/*   Updated: 2025/11/25 18:07:06 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "libft.h"

void	dump(char **str, int words)
{
	while (words > 0)
	{
		words--;
		free(str[words]);
	}
	free(str);
}

char	**cpy_2d_array(char **envp)
{
	char	**res;
	int		i;
	int		var_nbr;

	if (!envp)
		return (NULL);
	var_nbr = 0;
	while (envp && envp[var_nbr])
		var_nbr++;
	res = malloc(sizeof(char *) * (var_nbr + 1));
	if (!res)
		return (NULL);
	i = 0;
	while (envp && envp[i])
	{
		res[i] = ft_strdup(envp[i]);
		if (!res[i])
			return (dump(res, i), NULL);
		i++;
	}
	res[i] = NULL;
	return (res);
}

char	*get_var_name(char *var)
{
	char	*var_name;
	int		i;
	int		len;

	i = 0;
	len = 0;
	if (!var)
		return (NULL);
	while (var && var[len] && var[len] != '=')
		len++;
	var_name = malloc(sizeof(char) * (len + 2));
	if (!var_name)
		return (NULL);
	while (i <= len)
	{
		var_name[i] = var[i];
		i++;
	}
	var_name[i] = '\0';
	return (var_name);
}

int	is_valid_var(char *str)
{
	int	i;

	i = 0;
	if (str && (str[0] == '='
			|| (str[0] >= '0' && str[0] <= '9')))
		return (0);
	while (str && str[i])
	{
		if (str[i] == '=')
			break ;
		if (!(str[i] >= 'a' && str[i] <= 'z')
			&& !(str[i] >= 'A' && str[i] <= 'Z')
			&& !(str[i] >= '0' && str[i] <= '9')
			&& str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}
