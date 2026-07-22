/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smarceny <smarceny@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/30 12:51:10 by smarceny          #+#    #+#             */
/*   Updated: 2025/05/02 11:11:08 by smarceny         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
#include <unistd.h> 
static void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}
*/
void	ft_putnbr_fd(int n, int fd)
{
	if (n >= 0)
	{
		if (n >= 10)
		{
			ft_putnbr_fd(n / 10, fd);
			ft_putnbr_fd(n % 10, fd);
		}
		else
		{
			n += 48;
			ft_putchar_fd(n, fd);
		}
		return ;
	}
	if (n < 0)
	{
		write(fd, "-", 1);
		if (n <= -10)
			ft_putnbr_fd((n / 10) * -1, fd);
		ft_putnbr_fd((n % 10) * -1, fd);
	}
}

/*
#include <fcntl.h>
int	main(void)
{
	int fd = open("test", O_WRONLY, O_APPEND);
	ft_putnbr_fd(1028361096, fd);
}
*/
