/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_back.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 15:41:09 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/12 11:31:43 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_back(t_list **lst, t_list *new)
{
	t_list	*current_node;

	if (!lst || !new)
		return ;
	if (!(*lst))
	{
		*lst = new;
		return ;
	}
	current_node = *lst;
	while (current_node->next != NULL)
		current_node = current_node->next;
	current_node->next = new;
}

/* #include <stdio.h>
int	main(void)
{
	t_list	*old = ft_lstnew("Babybel");
	t_list	*new = ft_lstnew("Vachekiri");
	t_list	**lst = &old;
	
	printf("(lst) content: %s | 
	next: %s \n", (char *)old->content, (char*)old->next);
	printf("(new) content: %s |
	 next: %s \n", (char *)new->content, (char *)new->next);
	ft_lstadd_back(lst, new);
	printf("(lst) content: %s | 
	next: %p \n", (char *)old->content, (char*)old->next);
	printf("(new) content: %s | 
	next: %p \n", (char *)new->content, (char *)new->next);
	printf("(next) content: %s | 
	next: %p \n", (char *)old->next->content, old->next->next);
	ft_lstadd_back(lst, new);
}  */