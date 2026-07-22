/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/29 10:59:12 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/06 18:01:49 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *s, int c)
{
	int	i;
	int	s_len;

	i = 0;
	s_len = ft_strlen(s);
	while (i <= s_len)
	{
		if (s[i] == (char)c)
			return (((char *)&s[i]));
		i++;
	}
	return (NULL);
}
/*
#include <stdio.h>
int main(void)
{

    const char *str = "Pearl Maya";
    int c = ' ';
    int cnull = '\0';


    //REAL FUNC
    printf("%s\n", strchr(str, c));
    printf("%s", strchr(str, cnull));

    printf("\n====================\n");

    //MY FUNC
    printf("%s\n", ft_strchr(str, c));
    printf("%s\n", ft_strchr(str, cnull));
}
*/