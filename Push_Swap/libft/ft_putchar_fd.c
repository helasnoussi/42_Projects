/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putchar_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 16:20:14 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/03 16:45:51 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"

void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}

/*
int main (void)
{
	ft_putchar_fd('B', 1);
	ft_putchar_fd('E', 1);
	ft_putchar_fd('\n', 1);
	return (0);
}

c: Le caractère à écrire.
fd: Le descripteur de fichier sur lequel écrire.
Description: Écrit le caractère ’c’ sur le descripteur de
fichier donné.
Commande: write.
*/
