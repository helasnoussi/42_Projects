/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 18:11:31 by helsnous          #+#    #+#             */
/*   Updated: 2025/06/28 12:47:29 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	validate_args(char **args, t_stack_node **stack, int ac)
{
	int	n;
	int	i;

	i = 0;
	while (args[i])
	{
		if (error_syntax(args[i]) || !ft_atoi_strict(args[i], &n)
			|| error_duplicate(*stack, n))
		{
			free_stack(stack);
			if (ac == 2)
				free_split(args);
			return (0);
		}
		add_node(stack, n);
		i++;
	}
	return (1);
}
