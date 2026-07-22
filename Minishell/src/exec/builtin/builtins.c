/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 00:35:50 by smarceny          #+#    #+#             */
/*   Updated: 2025/12/15 16:56:08 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "libft.h"

int	check_if_builtin(char *arg)
{
	if (!arg)
		return (IS_NOT_BUILTIN);
	if (ft_strcmp("cd", arg))
		return (IS_CHANGE_DIR);
	if (ft_strcmp("echo", arg))
		return (IS_ECHO);
	if (ft_strcmp("pwd", arg))
		return (IS_PRINT_CURR_DIR);
	if (ft_strcmp("export", arg))
		return (IS_EXPORT);
	if (ft_strcmp("unset", arg))
		return (IS_UNSET);
	if (ft_strcmp("env", arg))
		return (IS_ENV);
	if (ft_strcmp("exit", arg))
		return (IS_EXIT);
	return (IS_NOT_BUILTIN);
}

void	exec_builtin(t_data *cache, char **argv)
{
	if (check_if_builtin(argv[0]) == IS_CHANGE_DIR)
		cache->status = change_directory(cache, argv, cache->envp);
	if (check_if_builtin(argv[0]) == IS_PRINT_CURR_DIR)
		cache->status = print_working_directory();
	if (check_if_builtin(argv[0]) == IS_ECHO)
		cache->status = echo(argv);
	if (check_if_builtin(argv[0]) == IS_ENV)
		cache->status = environment(argv, cache->envp);
	if (check_if_builtin(argv[0]) == IS_EXPORT)
		cache->status = export(cache, argv);
	if (check_if_builtin(argv[0]) == IS_UNSET)
		cache->status = unset(cache, argv);
	if (check_if_builtin(argv[0]) == IS_EXIT)
		ft_exit(cache, argv);
}

int	check_arg_amount(char **argv)
{
	int	i;

	i = 0;
	if (!argv)
		return (0);
	while (argv && argv[i])
		i++;
	return (i);
}
