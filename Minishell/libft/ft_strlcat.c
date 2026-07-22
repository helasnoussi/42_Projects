/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 17:27:28 by smarceny          #+#    #+#             */
/*   Updated: 2025/04/30 13:45:44 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t siz)
{
	size_t	i;
	size_t	src_len;
	size_t	dst_len;

	src_len = ft_strlen(src);
	dst_len = ft_strlen(dst);
	i = 0;
	if (siz <= dst_len)
		return (siz + src_len);
	while (dst_len + i < siz - 1 && src[i])
	{
		dst[dst_len + i] = src[i];
		i++;
	}
	dst[dst_len + i] = '\0';
	return (src_len + dst_len);
}
/*
#include <bsd/string.h>
#include <stdio.h>
int	main(void)
{
	char	dest[10] = "melimelo";
	char	*src = "char";

	printf("%zu\n", ft_strlcat(dest, src, 7));
	//printf("%zu\n", strlcat(dest, src, 7));
}
*/