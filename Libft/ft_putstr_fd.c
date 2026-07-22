/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 07:07:14 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/04 08:12:01 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putstr_fd(char *s, int fd)
{
	char	*ptr;

	ptr = s;
	while (*ptr)
	{		
		ft_putchar_fd(*ptr, fd);
		ptr++;
	}
}

/*
int main(void)
{
	char	test_str[] = "seul au monde";

	ft_putstr_fd(test_str, 1);
	ft_putchar_fd('\n', 1);
	return (0);
}

s: La chaîne de caractères à écrire.
fd: Le descripteur de fichier sur lequel écrire.
Description: Écrit la chaîne de caractères ’s’ sur le
descripteur de fichier donné
*/
