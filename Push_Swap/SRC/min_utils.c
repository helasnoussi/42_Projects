/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   min_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/24 13:02:15 by helsnous          #+#    #+#             */
/*   Updated: 2025/06/27 18:24:18 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	min_on_top(t_stack_node **a)
{
	while ((*a)->nbr != find_min(*a)->nbr)
	{
		if (find_min(*a)->sup_median)
			ra(a, false);
		else
			rra(a, false);
	}
}

void	print_stack(const char *title, t_stack_node *stack)
{
	if (title)
		fprintf(stderr, "%s: [", title);
	else
		fprintf(stderr, "[");
	while (stack)
	{
		fprintf(stderr, " %d", stack->nbr);
		stack = stack->next;
	}
	fprintf(stderr, " ]\n");
}
