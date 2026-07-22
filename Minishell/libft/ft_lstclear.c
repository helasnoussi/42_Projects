/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 18:38:30 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/12 11:36:51 by smarceny         ###   ########.fr       */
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
}
 */
void	ft_lstclear(t_list	**lst, void (*del)(void *))
{
	t_list	*keep_next;

	if (!lst)
		return ;
	if (!(*lst))
		free(*lst);
	while (*lst)
	{
		keep_next = (*lst)->next;
		del((*lst)->content);
		free((*lst));
		(*lst) = keep_next;
	}
}

/* int	main(void)
{
	t_list *first = ft_lstnew("Ace Attorney");
	t_list *second = ft_lstnew("Investigation");
	t_list *third = ft_lstnew("Miles Edgeworth");

	ft_lstadd_back(&first, second);
	ft_lstadd_back(&first, third);
	
	ft_lstclear(&first, &randomfunc);	
} */