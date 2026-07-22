/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 11:26:32 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/06 18:03:09 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int	s_len;
	int	i;
	int	last_i;

	i = 0;
	last_i = -1;
	s_len = ft_strlen(s);
	while (i <= s_len)
	{
		if (s[i] == (char)c)
			last_i = i;
		i++;
	}
	if (last_i != -1)
		return ((char *)&s[last_i]);
	return (0);
}
/*
#include <stdio.h>
int main(void)
{
    const char *str = "";
    int c = 98;
    int cnull = '\0';


    //REAL FUNC
    printf("%s\n", strrchr(str, c));
    printf("%s", strrchr(str, cnull));

    printf("\n====================\n");

    //MY FUNC
    printf("%s\n", ft_strrchr(str, c));
    printf("%s\n", ft_strrchr(str, cnull));
}
*/