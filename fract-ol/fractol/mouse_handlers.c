/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_handlers.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 10:15:00 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/14 11:54:45 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"
#include <../minilibx-linux/mlx.h>
#include <X11/X.h>
#include <stdio.h>
#include <stdlib.h>

void	handle_mouse_click(int button, int x, int y, t_fractal *fractal)
{
	if (button == 1)
	{
		fractal->mouse_x = x;
		fractal->mouse_y = y;
		fractal->mouse_pressed = 1;
	}
	else if (button == 3)
	{
		fractal->mouse_x = x;
		fractal->mouse_y = y;
		fractal->mouse_pressed = 3;
		if (!ft_strncmp(fractal->name, "Julia", 5))
		{
			fractal->julia_x = (map(x, -2.0, 2.0, fractal->width)
					* fractal->zoom);
			fractal->julia_y = (map(y, 2.0, -2.0, fractal->height)
					* fractal->zoom);
			fractal_render(fractal);
		}
	}
}

void	handle_mouse_scroll(int button, int x, int y, t_fractal *fractal)
{
	if (button == 4)
	{
		zoom_at_point(fractal, x, y, 0.9);
	}
	else if (button == 5)
	{
		zoom_at_point(fractal, x, y, 1.1);
	}
}

int	mouse_handler(int button, int x, int y, t_fractal *fractal)
{
	if (button == 1 || button == 3)
		handle_mouse_click(button, x, y, fractal);
	else if (button == 4 || button == 5)
		handle_mouse_scroll(button, x, y, fractal);
	return (0);
}
