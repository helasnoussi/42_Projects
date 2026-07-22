/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rot.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/17 10:25:28 by helsnous          #+#    #+#             */
/*   Updated: 2025/06/24 17:00:41 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	reverse_rot(t_stack_node **stack)
{
	t_stack_node	*last;

	if (!*stack || !(*stack)->next)
		return ;
	last = find_last(*stack);
	if (last->prev)
		last->prev->next = NULL;
	last->prev = NULL;
	if (last)
	{
		last->next = *stack;
		(*stack)->prev = last;
		*stack = last;
	}
}

void	rra(t_stack_node **a, bool print)
{
	reverse_rot(a);
	if (!print)
		ft_printf("rra\n");
}

void	rrb(t_stack_node **b, bool print)
{
	reverse_rot(b);
	if (!print)
		ft_printf("rrb\n");
}

void	rrr(t_stack_node **a, t_stack_node **b, bool print)
{
	reverse_rot(a);
	reverse_rot(b);
	if (!print)
		ft_printf("rrr\n");
}
