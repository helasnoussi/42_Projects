/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstlast.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 15:00:41 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/12 11:46:25 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

t_list	*ft_lstlast(t_list *lst)
{
	t_list	*keep_previous_node;
	t_list	*current_node;

	if (!lst)
		return (0);
	keep_previous_node = lst;
	current_node = lst->next;
	while (current_node != NULL)
	{
		keep_previous_node = current_node;
		current_node = current_node->next;
	}
	return (keep_previous_node);
}

/* #include <stdio.h>
int	main(void)
{
	t_list	*old = ft_lstnew("Babybel");
	t_list	*new = ft_lstnew("Vachekiri");
	t_list	**lst = &old;
	
	ft_lstadd_front(lst, new);
	t_list *last = ft_lstlast(old);
	printf("%s | %p \n", (char *)last->content, last->next);
} */