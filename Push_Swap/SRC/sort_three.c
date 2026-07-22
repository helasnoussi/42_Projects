/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_three.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/13 17:46:58 by helsnous          #+#    #+#             */
/*   Updated: 2025/06/27 08:52:03 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_three(t_stack_node **a)
// Turkich algorythme
{
	t_stack_node	*biggest_node;

	if (stack_len(*a) < 2)
		return ;
	if (stack_len(*a) == 2)
	{
		if ((*a)->nbr > (*a)->next->nbr)
			sa(a, false);
		return ;
	}
	biggest_node = find_max(*a);
	if (biggest_node == *a)
		ra(a, false);
	else if ((*a)->next == biggest_node)
	{
		rra(a, false);
	}
	if ((*a)->nbr > (*a)->next->nbr)
	{
		sa(a, false);
	}
}
