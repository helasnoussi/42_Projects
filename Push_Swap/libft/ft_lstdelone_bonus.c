/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 15:46:00 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/06 16:25:03 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstdelone(t_list *lst, void (*del)(void *))
{
	if (!lst || !del)
		return ;
	del(lst->content);
	free(lst);
}

/*
Paramètres lst: L’élément à free
del: L’adresse de la fonction permettant de
supprimer le contenu de l’élément.
Fonctions externes autorisées free
Description Libère la mémoire de l’élément passé en argument en
utilisant la fonction ’del’ puis avec free.
La mémoire de ’next’ ne doit pas être free.*/
