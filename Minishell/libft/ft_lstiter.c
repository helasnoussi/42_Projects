/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstiter.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 18:41:33 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/12 11:43:04 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/* #include <stdio.h>
void	randomfunc(void *content)
{
	if (content)
		printf("content is : %s\n", (char *)content);
	else
		printf("content never ended up here");
} */

void	ft_lstiter(t_list *lst, void (*f)(void *))
{
	t_list	*current_node;

	if (!lst)
		return ;
	else
		current_node = lst;
	while (current_node != NULL)
	{
		f(current_node->content);
		current_node = current_node->next;
	}
}

/* int	main(void)
{
	t_list *first = ft_lstnew("Ace Attorney");
	t_list *second = ft_lstnew("Investigation");
	t_list *third = ft_lstnew("Miles Edgeworth");

	ft_lstadd_back(&first, second);
	ft_lstadd_back(&first, third);
	
	ft_lstiter(first, &randomfunc);	
} */