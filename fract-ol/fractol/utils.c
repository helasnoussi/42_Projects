/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 12:15:52 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/14 11:35:51 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	ft_strncmp(char *s1, const char *s2, int n)
{
	if (s1 == NULL || s2 == NULL || n < 0)
		return (0);
	while (*s1 == *s2 && *s1 && n > 0 && *s1 != '\0')
	{
		s1++;
		s2++;
		n--;
	}
	return (*s1 - *s2);
}

void	putstr_fd(char *s, int fd)
{
	if (s == NULL || fd < 0)
		return ;
	while (*s)
	{
		write(fd, s, 1);
		s++;
	}
}

void	set_pixel_put(int x, int y, t_img *img, int color)
{
	int	offset;

	offset = (y * img->size_line + x * (img->bpp / 8));
	*(unsigned *)(img->pixels_ptr + offset) = color;
}
