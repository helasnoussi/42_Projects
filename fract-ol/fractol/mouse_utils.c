/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 10:00:00 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/14 11:37:52 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	zoom_at_point(t_fractal *fractal, int x, int y, double zoom_factor)
{
	double	mouse_re;
	double	mouse_im;

	mouse_re = ((double)x / fractal->width) * 4.0 * fractal->zoom
		+ fractal->shift_x - 2.0 * fractal->zoom;
	mouse_im = ((double)y / fractal->height) * 4.0 * fractal->zoom
		+ fractal->shift_y - 2.0 * fractal->zoom;
	fractal->zoom *= zoom_factor;
	if (fractal->zoom < 1e-12)
		fractal->zoom = 1e-12;
	fractal->shift_x = mouse_re - ((double)x / fractal->width) * 4.0
		* fractal->zoom + 2.0 * fractal->zoom;
	fractal->shift_y = mouse_im - ((double)y / fractal->height) * 4.0
		* fractal->zoom + 2.0 * fractal->zoom;
	fractal_render(fractal);
}

int	mouse_release(int button, int x, int y, t_fractal *fractal)
{
	if (button == 1 || button == 3)
	{
		fractal->mouse_pressed = 0;
		if (!ft_strncmp(fractal->name, "Julia", 5))
			julia_track(x, y, fractal);
	}
	return (0);
}

int	julia_track(int x, int y, t_fractal *fractal)
{
	if (!ft_strncmp(fractal->name, "Julia", 5))
	{
		fractal->julia_x = (map(x, -2.0, 2.0, fractal->width) * fractal->zoom)
			+ fractal->shift_x;
		fractal->julia_y = (map(y, 2.0, -2.0, fractal->height) * fractal->zoom)
			+ fractal->shift_y;
		fractal_render(fractal);
	}
	return (0);
}

int	mouse_move(int x, int y, t_fractal *fractal)
{
	double	delta_x;
	double	delta_y;

	if (fractal->mouse_pressed == 1)
	{
		delta_x = (x - fractal->mouse_x) * fractal->zoom * 0.002;
		delta_y = (y - fractal->mouse_y) * fractal->zoom * 0.002;
		fractal->shift_x -= delta_x;
		fractal->shift_y += delta_y;
		fractal->mouse_x = x;
		fractal->mouse_y = y;
		fractal_render(fractal);
	}
	else if (fractal->mouse_pressed == 3 && !ft_strncmp(fractal->name, "Julia",
			5))
	{
		fractal->julia_x = map(x, -2.0, 2.0, fractal->width);
		fractal->julia_y = map(y, 2.0, -2.0, fractal->height);
		fractal_render(fractal);
	}
	return (0);
}
