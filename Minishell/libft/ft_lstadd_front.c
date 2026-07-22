/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstadd_front.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 22:32:32 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/12 11:45:18 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstadd_front(t_list **lst, t_list *new)
{
	t_list	*old;

	old = *lst;
	*lst = new;
	new->next = old;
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
	printf("lst value : %p | old adr : %p 
	| new adr : %p \n", lst, &old, &new);
	ft_lstadd_front(lst, new);
	printf("(lst) content: %s | 
	next: %p \n", (char *)old->content, (char*)old->next);
	printf("(new) content: %s | 
	next: %p \n", (char *)new->content, (char *)new->next);
	printf("(next) content: %s |
	 next: %p \n", (char *)new->next->content, new->next->next);
	printf("lst value : %p | old adr 
	: %p | new adr : %p \n", lst, &old, &new);
} */