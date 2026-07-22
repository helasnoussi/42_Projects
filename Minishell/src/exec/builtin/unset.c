/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 16:10:27 by smarceny          #+#    #+#             */
/*   Updated: 2025/11/15 21:28:18 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include "minishell.h"
#include "execution.h"
#include "libft.h"

static void	unset_var(t_data *cache, char *var)
{
	char	**new;
	int		var_i;
	int		i;
	int		p;

	var_i = is_in_envp(cache->envp, var);
	new = malloc(sizeof(char *) * (check_arg_amount(cache->envp)));
	if (!new)
		return ;
	i = 0;
	p = 0;
	while (cache->envp && cache->envp[i])
	{
		if (i == var_i)
			i++;
		else
			new[p++] = cache->envp[i++];
	}
	new[p] = NULL;
	free(cache->envp[var_i]);
	free(cache->envp);
	cache->envp = new;
}

static int	is_valid_format(char *format)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (format && format[i])
	{
		if (format[i] == '=')
			count ++;
		i++;
	}
	if (count != 1)
		return (0);
	return (1);
}

static int	to_undeclare(char **exp_envp, char *format)
{
	int	i;

	i = 0;
	while (exp_envp && exp_envp[i])
	{
		if (ft_strnstr(exp_envp[i], format, ft_strlen(exp_envp[i])))
			return (i);
		i++;
	}
	return (-1);
}

static void	undeclare(t_data *cache, char *format)
{
	char	**new;
	int		i;
	int		p;
	int		var_i;

	new = malloc(sizeof(char *) * (check_arg_amount(cache->exp_envp)));
	if (!new)
		return ;
	var_i = to_undeclare(cache->exp_envp, format);
	if (var_i == -1)
		return (free(new));
	i = 0;
	p = 0;
	while (cache->exp_envp && cache->exp_envp[i])
	{
		if (i == var_i)
			i++;
		else
			new[p++] = cache->exp_envp[i++];
	}
	new[p] = NULL;
	free(cache->exp_envp[var_i]);
	free(cache->exp_envp);
	cache->exp_envp = new;
}

int	unset(t_data *cache, char **argv)
{
	char	*format;
	int		i;

	i = 1;
	while (argv && argv[i])
	{
		format = ft_strjoin(argv[i], "=");
		if (is_valid_format(format) && is_in_envp(cache->envp, format) != -1)
		{
			unset_var(cache, argv[i]);
			undeclare(cache, format);
		}
		free(format);
		i++;
	}
	return (0);
}
