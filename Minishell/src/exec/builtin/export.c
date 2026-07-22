/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/18 18:04:49 by smarceny          #+#    #+#             */
/*   Updated: 2025/12/15 16:55:47 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "minishell.h"
#include "execution.h"
#include "libft.h"

static void	replace_exp_var(t_data *cache, char *ref)
{
	char	**new_exp_envp;
	char	*var_name;
	int		i;
	int		p;

	new_exp_envp = malloc(sizeof(char *)
			* (check_arg_amount(cache->exp_envp) + 1));
	if (!new_exp_envp)
		return ;
	i = 0;
	p = 0;
	while (cache->exp_envp && cache->exp_envp[i])
	{
		var_name = get_var_name(ref);
		if (ft_strnstr(cache->exp_envp[i],
				var_name, ft_strlen(cache->exp_envp[i])))
			free(cache->exp_envp[i++]);
		else
			new_exp_envp[p++] = cache->exp_envp[i++];
		free(var_name);
	}
	new_exp_envp[p++] = create_exp_line(ref);
	new_exp_envp[p] = NULL;
	free(cache->exp_envp);
	cache->exp_envp = new_exp_envp;
}

static void	put_exp_var(t_data *cache, char *ref)
{
	char	**new_exp_envp;
	int		i;

	new_exp_envp = malloc(sizeof(char *)
			* (check_arg_amount(cache->exp_envp) + 2));
	if (!new_exp_envp)
		return ;
	i = 0;
	while (cache->exp_envp && cache->exp_envp[i])
	{
		new_exp_envp[i] = cache->exp_envp[i];
		i++;
	}
	new_exp_envp[i++] = create_exp_line(ref);
	new_exp_envp[i] = NULL;
	free(cache->exp_envp);
	cache->exp_envp = new_exp_envp;
}

static void	change_envp(t_data *cache, char *ref)
{
	int	exists;

	exists = is_in_envp(cache->envp, ref);
	if (exists != -1)
	{
		replace_env_var(cache, ref);
		replace_exp_var(cache, ref);
	}
	else
	{
		put_env_var(cache, ref);
		if (found_declare(cache, ref) > 0)
			replace_declare(cache, ref);
		else
			put_exp_var(cache, ref);
	}
}

char	**create_export_envp(char **envp)
{
	int		i;
	char	**res;

	i = 0;
	res = malloc(sizeof(char *) * (check_arg_amount(envp) + 1));
	if (!res)
		return (NULL);
	while (envp && envp[i])
	{
		res[i] = create_exp_line(envp[i]);
		if (!res[i])
			return (NULL);
		i++;
	}
	res[i] = NULL;
	return (res);
}

int	export(t_data *cache, char **argv)
{
	int	i;

	if (check_arg_amount(argv) == 1)
		return (print_export_vars(cache->exp_envp));
	i = 1;
	while (argv && argv[i])
	{
		if (!is_valid_var(argv[i]))
			display_export_msg(argv[i]);
		else
		{
			if (ft_strnstr(argv[i], "=",
					ft_strlen(argv[i])))
				change_envp(cache, argv[i]);
			else
				add_declare(cache, argv[i]);
		}
		i++;
	}
	return (0);
}
