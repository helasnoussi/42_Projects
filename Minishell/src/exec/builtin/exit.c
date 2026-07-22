/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 16:54:49 by smarceny          #+#    #+#             */
/*   Updated: 2026/01/09 15:30:26 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>
#include "minishell.h"
#include "execution.h"
#include "parsing.h"
#include "libft.h"

static int	is_alpha(char c)
{
	return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'));
}

static int	found_alpha(char *argv)
{
	int	i;

	i = 0;
	while (argv && argv[i])
	{
		if (is_alpha(argv[i]))
			return (1);
		i++;
	}
	return (0);
}

static int	is_limit(char *status)
{
	if (!ft_strncmp("-9223372036854775808", status, 19))
	{
		if (status[19] == '9' || status[20] != '\0')
			return (1);
	}
	else if (!ft_strncmp("9223372036854775807", status, 18))
	{
		if (status[18] == '8' || status[18] == '9'
			|| status[19] != '\0')
			return (1);
	}
	return (0);
}

void	ft_exit(t_data *cache, char **argv)
{
	int	keep_status;

	if ((argv && argv[1] && found_alpha(argv[1]))
		|| (argv && argv[1] && is_limit(argv[1])))
	{
		ft_putstr_fd("exit\n", 1);
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(argv[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		free_cache(cache, 1);
		exit(2);
	}
	if (argv && argv[1] && check_arg_amount(argv) > 2)
	{
		ft_putstr_fd("exit\n", 1);
		display_error_msg(argv[0], TOO_MANY_ARGS);
		return ;
	}
	else if (argv && argv[1] && check_arg_amount(argv) == 2)
		keep_status = ft_atoi(argv[1]);
	else
		keep_status = cache->status;
	free_cache(cache, 1);
	ft_putstr_fd("exit\n", 1);
	exit(keep_status);
}
