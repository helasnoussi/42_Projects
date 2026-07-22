/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 19:02:23 by smarceny          #+#    #+#             */
/*   Updated: 2025/11/25 19:07:06 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include "libft.h"
#include "minishell.h"

static int	is_valid_option(char *arg)
{
	int	i;

	i = 1;
	if (!arg)
		return (0);
	if (arg[0] != '-')
		return (0);
	while (arg && arg[i])
	{
		if (arg[i] != 'n')
			return (0);
		i++;
	}
	return (1);
}

int	echo(char **argv)
{
	int	i;
	int	option;

	if (!argv)
		return (0);
	i = 1;
	option = 0;
	while (is_valid_option(argv[i]))
	{
		option = 1;
		i++;
	}
	while (argv && argv[i])
	{
		write(1, argv[i], ft_strlen(argv[i]));
		i++;
		if (argv[i])
			write(1, " ", 1);
	}
	if (!option)
		write(1, "\n", 1);
	return (0);
}
