/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 16:00:23 by helsnous          #+#    #+#             */
/*   Updated: 2025/06/28 12:57:25 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_atoi_strict(const char *str, int *out)
{
	long long	n;
	int			sign;
	int			i;

	n = 0;
	sign = 1;
	i = 0;
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == ' ')
		i++;
	if (str[i] == '-' || str[i] == '+')
		if (str[i++] == '-')
			sign = -1;
	if (str[i] < '0' || str[i] > '9')
		return (0);
	while (str[i] >= '0' && str[i] <= '9')
	{
		n = n * 10 + (str[i++] - '0');
		if ((sign == 1 && n > INT_MAX) || (sign == -1 && - n < INT_MIN))
			return (0);
	}
	if (str[i] != '\0')
		return (0);
	*out = (int)(sign * n);
	return (1);
}

void	add_node(t_stack_node **stack, int n)
{
	t_stack_node	*node;
	t_stack_node	*last_node;

	if (!stack)
		return ;
	node = malloc(sizeof(t_stack_node));
	if (!node)
		free_errors(stack);
	node->nbr = n;
	node->next = NULL;
	if (!(*stack))
	{
		node->prev = NULL;
		*stack = node;
	}
	else
	{
		last_node = find_last(*stack);
		last_node->next = node;
		node->prev = last_node;
	}
}

void	init_stack_a(t_stack_node **a, char **argv)
{
	int	n;
	int	i;

	i = 0;
	while (argv[i])
	{
		if (error_syntax(argv[i]))
			free_errors(a);
		if (!ft_atoi_strict(argv[i], &n))
		{
			free_errors(a);
		}
		if (error_duplicate(*a, n))
			free_errors(a);
		add_node(a, n);
		i++;
	}
}

t_stack_node	*get_lower_cost(t_stack_node *stack)
{
	if (!stack)
		return (NULL);
	while (stack)
	{
		if (stack->lower_value)
			return (stack);
		stack = stack->next;
	}
	return (NULL);
}

void	prep_for_push(t_stack_node **stack, t_stack_node *target,
		char stack_name)
{
	int	stack_size;
	int	target_index;

	stack_size = stack_len(*stack);
	target_index = target->index;
	if (target_index <= stack_size / 2)
	{
		while (*stack != target)
		{
			if (stack_name == 'a')
				ra(stack, false);
			else if (stack_name == 'b')
				rb(stack, false);
		}
	}
	else
	{
		while (*stack != target)
		{
			if (stack_name == 'a')
				rra(stack, false);
			else if (stack_name == 'b')
				rrb(stack, false);
		}
	}
}
