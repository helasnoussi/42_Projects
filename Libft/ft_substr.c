/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 08:35:56 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/15 14:04:33 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*substr;
	size_t	s_len;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (start >= s_len)
		return (ft_strdup(""));
	if (len > s_len - start)
		len = s_len - start;
	substr = (char *)malloc(sizeof(char) * (len + 1));
	if (!substr)
		return (NULL);
	ft_strlcpy(substr, s + start, len + 1);
	substr[len] = '\0';
	return (substr);
}

/*
int	main(void)
{
	const char	str1[] = "tu es toute belle";

		char *str2 = ft_substr(str1, 5, 18); // Exemple: extraire "tu es"
	if (str2 != NULL)
	{
		printf("Substring: %s\n", str2);
		free(str2);//liberer la memoire
	}
	else
	{
		printf("memoire insuffisante.\n");
	}
	return (0);
}

Description: Alloue (avec malloc(3)) et retourne une chaîne de
caractères issue de la chaîne ’s’.
Cette nouvelle chaîne commence à l’index ’start’ et
a pour taille maximale ’len'.
Parametres:
s: La chaîne de laquelle extraire la nouvelle
chaîne.
start: L’index de début de la nouvelle chaîne dans
la chaîne ’s’.
len: La taille maximale de la nouvelle chaîne.
*/
