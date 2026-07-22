/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_declare.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 17:06:30 by smarceny          #+#    #+#             */
/*   Updated: 2025/11/15 21:25:13 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "minishell.h"
#include "execution.h"
#include "libft.h"

int	is_in_exp_envp(char **envp, char **exp_envp, char *ref)
{
	int		i;
	char	*format;

	i = 0;
	format = ft_strjoin(ref, "=");
	if (is_in_envp(envp, format) != -1)
	{
		free(format);
		return (1);
	}
	free(format);
	while (exp_envp && exp_envp[i])
	{
		if (ft_strnstr(exp_envp[i], ref, ft_strlen(exp_envp[i])))
			return (1);
		i++;
	}
	return (0);
}

void	add_declare(t_data *cache, char *ref)
{
	char	**new_exp_envp;
	int		i;

	i = 0;
	if (is_in_exp_envp(cache->envp, cache->exp_envp, ref))
		return ;
	new_exp_envp = malloc(sizeof(char *)
			* (check_arg_amount(cache->exp_envp) + 2));
	if (!new_exp_envp)
		return ;
	while (cache->exp_envp && cache->exp_envp[i])
	{
		new_exp_envp[i] = cache->exp_envp[i];
		i++;
	}
	new_exp_envp[i] = ft_strjoin("declare -x ", ref);
	new_exp_envp[i] = ft_strjoin_free(new_exp_envp[i], "\n");
	new_exp_envp[++i] = NULL;
	free(cache->exp_envp);
	cache->exp_envp = new_exp_envp;
}

void	replace_declare(t_data *cache, char *ref)
{
	char	**new_exp_envp;
	int		var_i;
	int		i;
	int		p;

	new_exp_envp = malloc(sizeof(char *)
			* (check_arg_amount(cache->exp_envp) + 1));
	if (!new_exp_envp)
		return ;
	i = 0;
	p = 0;
	var_i = found_declare(cache, ref);
	while (cache->exp_envp && cache->exp_envp[i])
	{
		if (i == var_i)
			free(cache->exp_envp[i++]);
		else
			new_exp_envp[p++] = cache->exp_envp[i++];
	}
	new_exp_envp[p++] = create_exp_line(ref);
	new_exp_envp[p] = NULL;
	free(cache->exp_envp);
	cache->exp_envp = new_exp_envp;
}

int	is_declared(char *exp_envp_str, char *ref)
{
	int		i;
	int		p;

	i = 11;
	p = 0;
	while (exp_envp_str && ref && exp_envp_str[i + p] == ref[p])
		p++;
	if (exp_envp_str && ref && exp_envp_str[i + p] == '\n' && ref[p] == '=')
		return (1);
	return (0);
}

int	found_declare(t_data *cache, char *ref)
{
	int	i;
	int	res;

	i = 0;
	while (cache->exp_envp && cache->exp_envp[i])
	{
		res = is_declared(cache->exp_envp[i], ref);
		if (res)
			return (i);
		i++;
	}
	return (-1);
}
