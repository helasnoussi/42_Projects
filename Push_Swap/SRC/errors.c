/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/18 10:10:53 by helsnous          #+#    #+#             */
/*   Updated: 2025/06/28 12:59:15 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	error_syntax(char *str_n)
{
	int	i;

	i = 0;
	if (!str_n || !*str_n)
		return (1);
	if (str_n[i] == '+' || str_n[i] == '-')
		i++;
	if (!str_n[i])
		return (1);
	while (str_n[i])
	{
		if (str_n[i] < '0' || str_n[i] > '9')
			return (1);
		i++;
	}
	return (0);
}

int	error_duplicate(t_stack_node *a, int n)
{
	if (!a)
		return (0);
	while (a)
	{
		if (a->nbr == n)
			return (1);
		a = a->next;
	}
	return (0);
}

void	free_stack(t_stack_node **stack)
{
	t_stack_node	*tmp;

	if (!stack || !*stack)
		return ;
	while (*stack)
	{
		tmp = (*stack)->next;
		free(*stack);
		*stack = tmp;
	}
	*stack = NULL;
}

void	free_errors(t_stack_node **a)
{
	free_stack(a);
	ft_printf("error\n");
	exit(1);
}

void	ft_error(void)
{
	write(1, "Error\n", 6);
}
