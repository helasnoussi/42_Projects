/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   change_directory.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 13:53:09 by smarceny          #+#    #+#             */
/*   Updated: 2025/11/15 21:21:26 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <unistd.h>
#include "execution.h"
#include "libft.h"

/*
** Im gonna change a major part of cd
** The path will now be on the stack
** I'm gonna point on each path in the env
** Implement cd "-"
** Change get_home_path so I point at the right thing (which is ?)
*/

static char	*get_cwd_path(char **envp, char *arg)
{
	char	*target;

	target = NULL;
	if (!arg)
	{
		target = get_the_var(envp, "HOME=");
		if (!target)
			write(2, "minishell: cd: HOME not set\n", 28);
		return (target);
	}
	if (ft_strcmp(arg, "-"))
	{
		target = get_the_var(envp, "OLDPWD=");
		if (!target)
			write(2, "minishell: cd: OLDPWD not set\n", 30);
		return (target);
	}
	else
		target = arg;
	return (target);
}

void	change_a_pwd(char **envp, char *pwd_name, char *path)
{
	char	*var_name;
	int		i;

	i = 0;
	while (envp && envp[i])
	{
		var_name = get_var_name(envp[i]);
		if (ft_strcmp(var_name, pwd_name))
		{
			free(envp[i]);
			envp[i] = ft_strjoin(pwd_name, path);
			free(var_name);
			break ;
		}
		free(var_name);
		i++;
	}
}

static void	update_cwd_envp(t_data *cache, char *oldpath)
{
	char	cwd[MAX_PATH_LENGTH];

	if (!getcwd(cwd, sizeof(cwd)))
		cwd[0] = '\0';
	if (!get_the_var(cache->envp, "OLDPWD="))
		add_a_pwd(cache, cache->envp, "OLDPWD=");
	change_a_pwd(cache->envp, "OLDPWD=", oldpath);
	if (get_the_var(cache->envp, "PWD="))
		change_a_pwd(cache->envp, "PWD=", cwd);
}

int	change_directory(t_data *cache, char **argv, char **envp)
{
	const char	*path;
	char		cwd[MAX_PATH_LENGTH];

	if (check_arg_amount(argv) > 2)
	{
		display_error_msg(argv[0], TOO_MANY_ARGS);
		return (1);
	}
	path = get_cwd_path(envp, argv[1]);
	if (!getcwd(cwd, sizeof(cwd)))
		cwd[0] = '\0';
	if (chdir(path) == -1)
	{
		perror("minishell: cd");
		return (1);
	}
	update_cwd_envp(cache, cwd);
	return (0);
}
