/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_stacks.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 12:29:54 by helsnous          #+#    #+#             */
/*   Updated: 2025/06/27 08:28:30 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	rotate_both(t_stack_node **a, t_stack_node **b,
		t_stack_node *lower_cost_node)
{
	while (*b != lower_cost_node->target_node && *a != lower_cost_node)
		rr(a, b, false);
	current_index(*a);
	current_index(*b);
}

static void	rev_rotate_both(t_stack_node **a, t_stack_node **b,
		t_stack_node *lower_cost_node)
{
	while (*b != lower_cost_node->target_node && *a != lower_cost_node)
		rrr(a, b, false);
	current_index(*a);
	current_index(*b);
}

static void	move_a_to_b(t_stack_node **a, t_stack_node **b)
{
	t_stack_node	*lower_cost_node;

	lower_cost_node = get_lower_cost(*a);
	if (lower_cost_node->sup_median && lower_cost_node->target_node->sup_median)
		rotate_both(a, b, lower_cost_node);
	else if (!(lower_cost_node->sup_median)
		&& !(lower_cost_node->target_node->sup_median))
		rev_rotate_both(a, b, lower_cost_node);
	prep_for_push(a, lower_cost_node, 'a');
	prep_for_push(b, lower_cost_node->target_node, 'b');
	pb(b, a, false);
}

static void	move_b_to_a(t_stack_node **a, t_stack_node **b)
{
	prep_for_push(a, (*b)->target_node, 'a');
	pa(a, b, false);
}

void	sort_stacks(t_stack_node **a, t_stack_node **b)
{
	int	len_a;

	len_a = stack_len(*a);
	if (len_a-- > 3 && !stack_sorted(*a))
	{
		pb(b, a, false);
	}
	if (len_a-- > 3 && !stack_sorted(*a))
	{
		pb(b, a, false);
	}
	while (len_a > 3 && !stack_sorted(*a))
	{
		init_nodes_a(*a, *b);
		move_a_to_b(a, b);
		len_a--;
	}
	sort_three(a);
	while (*b)
	{
		init_nodes_b(*a, *b);
		move_b_to_a(a, b);
	}
	current_index(*a);
	min_on_top(a);
}
