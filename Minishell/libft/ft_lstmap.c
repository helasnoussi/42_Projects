/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/10 14:43:20 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/12 15:33:26 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/* #include <stdio.h>
void	del(void *content)
{
	printf("lets say im deleting some");
	free(content);
}
void	*randomfunc(void *content)
{
	if (content)
		printf("content is : %s\n", (char *)content);
	else
		printf("content never ended up here\n");
	return (content);
} */

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*map;
	t_list	*new_lst;
	t_list	*new_node;

	if (!lst | !f | !del)
		return (NULL);
	new_lst = NULL;
	while (lst)
	{
		map = f(lst->content);
		new_node = ft_lstnew(map);
		if (!new_node)
		{
			del(map);
			ft_lstclear(&new_lst, del);
			return (NULL);
		}
		ft_lstadd_back(&new_lst, new_node);
		lst = lst->next;
	}
	return (new_lst);
}

/* int	main(void)
{
	t_list *first = ft_lstnew(NULL);
	t_list *second = ft_lstnew("Investigation");
	t_list *third = ft_lstnew("Miles Edgeworth");

	ft_lstadd_back(&first, second);
	ft_lstadd_back(&first, third);
	
	t_list *result = ft_lstmap(first, &randomfunc, &del);
	while (result)
	{
		printf("Je suis dans la boucle :) \n");
		printf("%s\n", (char *)result->content);
		result = result->next;
	}
} */