/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 17:49:26 by smarceny          #+#    #+#             */
/*   Updated: 2025/10/06 15:36:59 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	int		i;
	int		p;
	char	*join;

	p = 0;
	join = malloc((ft_strlen(s1) + ft_strlen(s2) + 1) * sizeof(char));
	if (!join)
		return (NULL);
	i = 0;
	while (s1[i])
		join[p++] = s1[i++];
	i = 0;
	while (s2[i])
		join[p++] = s2[i++];
	join[p] = '\0';
	return (join);
}

/*
#include <stdio.h>
int main(void)
{
    char *s1 = "ace attorney";
    char *s2 = " justice for all";
    
    printf("%s\n", ft_strjoin(s1, s2));
}
*/