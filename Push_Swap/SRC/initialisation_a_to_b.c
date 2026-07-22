/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialisation_a_to_b.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 10:13:43 by helsnous          #+#    #+#             */
/*   Updated: 2025/06/24 12:32:29 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	current_index(t_stack_node *stack)
{
	int	i;
	int	median;

	i = 0;
	if (!stack)
		return ;
	median = stack_len(stack) / 2;
	while (stack)
	{
		stack->index = i;
		if (i <= median)
			stack->sup_median = true;
		else
			stack->sup_median = false;
		stack = stack->next;
		i++;
	}
}

static void	set_target_a(t_stack_node *a, t_stack_node *b)
// recherche du target node pour a
{
	t_stack_node	*current_b;
	t_stack_node	*target_node;
	long			nearest_min_index;

	while (a)
	{
		nearest_min_index = LONG_MIN;
		current_b = b;
		while (current_b)
		{
			if (current_b->nbr < a->nbr && current_b->nbr > nearest_min_index)
			{
				nearest_min_index = current_b->nbr;
				target_node = current_b;
			}
			current_b = current_b->next;
		}
		if (nearest_min_index == LONG_MIN)
			a->target_node = find_max(b);
		else
			a->target_node = target_node;
		a = a->next;
	}
}

static void	push_cost_a(t_stack_node *a, t_stack_node *b)
{
	int	len_a;
	int	len_b;

	len_a = stack_len(a);
	len_b = stack_len(b);
	while (a)
	{
		a->push_cost = a->index;
		if (!(a->sup_median))
			a->push_cost = len_a - (a->index);
		if (a->target_node->sup_median)
			a->push_cost += a->target_node->index;
		else
			a->push_cost += len_b - (a->target_node->index);
		a = a->next;
	}
}

void	set_lower_cost(t_stack_node *stack)
{
	long			lower_value;
	t_stack_node	*lower_cost_node;

	if (!stack)
		return ;
	lower_value = LONG_MAX;
	lower_cost_node = NULL;
	while (stack)
	{
		if (stack->push_cost < lower_value)
		{
			lower_value = stack->push_cost;
			lower_cost_node = stack;
		}
		stack = stack->next;
	}
	if (lower_cost_node)
		lower_cost_node->lower_value = true;
}

void	init_nodes_a(t_stack_node *a, t_stack_node *b)
{
	current_index(a);
	current_index(b);
	set_target_a(a, b);
	push_cost_a(a, b);
	set_lower_cost(a);
}
