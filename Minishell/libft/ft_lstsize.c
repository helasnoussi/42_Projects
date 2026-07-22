/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstsize.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 14:26:18 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/12 11:44:18 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_lstsize(t_list *lst)
{
	t_list	*current_node;
	int		i;

	i = 1;
	if (!lst)
		return (0);
	current_node = lst->next;
	while (current_node != NULL)
	{
		current_node = current_node->next;
		i++;
	}
	return (i);
}

/* #include <stdio.h>
int	main(void)
{
	t_list	*old = ft_lstnew("Babybel");
	t_list	*new = ft_lstnew("Vachekiri");
	t_list	**lst = &old;
	
	ft_lstadd_front(lst, new);
	printf("%d\n", ft_lstsize(old));
} */