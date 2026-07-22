/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   environment.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 14:01:19 by smarceny          #+#    #+#             */
/*   Updated: 2025/11/15 21:15:14 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "execution.h"
#include "libft.h"

static int	print_envp(char **envp)
{
	int	i;

	i = 0;
	while (envp && envp[i])
	{
		printf("%s\n", envp[i]);
		i++;
	}
	return (0);
}

int	environment(char **argv, char **envp)
{
	if (!argv || !envp)
		return (1);
	if (check_arg_amount(argv) == 1)
		return (print_envp(envp));
	else
		display_error_msg(argv[0], TOO_MANY_ARGS);
	return (1);
}
