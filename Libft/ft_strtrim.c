/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 11:53:24 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/15 13:28:47 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_is_in_set(char c, const char *set)
{
	if (!set)
		return (0);
	while (*set)
	{
		if (c == *set)
		{
			return (1);
		}
		set++;
	}
	return (0);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	size_t	start;
	size_t	end;
	size_t	i;
	char	*trimmed;

	if (!s1)
		return (NULL);
	start = 0;
	while (s1[start] && ft_is_in_set(s1[start], set))
		start++;
	end = ft_strlen(s1);
	while (end > start && ft_is_in_set(s1[end - 1], set))
		end--;
	trimmed = (char *)malloc(sizeof(char) *(end - start + 1));
	if (!trimmed)
		return (NULL);
	i = 0;
	while (start < end)
		trimmed [i++] = s1[start++];
	trimmed[i] = '\0';
	return (trimmed);
}

/*
int main (void)
{
	char *s1 = " \t\n bonjour les amis \n\t  ";
	char *set = " \t\n";
	char *trimmed = ft_strtrim(s1, set);
	if (trimmed)
	{
		printf("Resultat : '%s'\n", trimmed);
                free(trimmed);
	}
	else 

	       	printf("erreur d'allocation de memoire ou entree invalide. \n");

	return (0);	
}

 * on commence par checker s'il y a le charactere dans le set,
 * on vrifie si le str ou le set  ne sont pas nul
 * on commence par enlever les separateurs des le debut de la chaine
 * quand tous les separarteurs sont enleves retourner un str vide
 * trouver le dernier caractere qui n'est pas dans le set
 * calculer la longeur du str trimme
 * allouer de la memoire pour le resultat
 * retourner NULL s'i n'ya pas suffisament de memoire
 * copier le contenu trimme dans str result
*/
