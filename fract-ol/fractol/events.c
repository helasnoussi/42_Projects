/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 20:55:10 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/14 09:27:54 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minilibx-linux/mlx.h"
#include "fractol.h"

int	close_handler(t_fractal *fractal)
{
	mlx_destroy_image(fractal->mlx_connection, fractal->mlx_image);
	mlx_destroy_window(fractal->mlx_connection, fractal->mlx_window);
	mlx_destroy_display(fractal->mlx_connection);
	free(fractal->mlx_connection);
	exit(EXIT_SUCCESS);
}

static void	handle_movement_keys(int keysym, t_fractal *fractal)
{
	if (keysym == XK_Left)
		fractal->shift_x += (0.1 * fractal->zoom);
	else if (keysym == XK_Right)
		fractal->shift_x -= (0.1 * fractal->zoom);
	else if (keysym == XK_Up)
		fractal->shift_y -= (0.1 * fractal->zoom);
	else if (keysym == XK_Down)
		fractal->shift_y += (0.1 * fractal->zoom);
}

static void	handle_color_keys(int keysym, t_fractal *fractal)
{
	if (keysym == 65451 || keysym == 43 || keysym == 61)
		fractal->color_scheme++;
	else if (keysym == 65453 || keysym == 45)
	{
		fractal->color_scheme--;
		if (fractal->color_scheme < 0)
			fractal->color_scheme = 7;
	}
}

static void	handle_zoom_keys(int keysym, t_fractal *fractal)
{
	int	center_x;
	int	center_y;

	center_x = fractal->width / 2;
	center_y = fractal->height / 2;
	if (keysym == 113)
		zoom_at_point(fractal, center_x, center_y, 10.0);
	else if (keysym == 119)
		zoom_at_point(fractal, center_x, center_y, 0.1);
	else if (keysym == 118)
		zoom_at_point(fractal, center_x, center_y, 1.05);
	else if (keysym == 99)
		zoom_at_point(fractal, center_x, center_y, 1.0 / 1.05);
}

int	key_handler(int keysym, t_fractal *fractal)
{
	if (keysym == XK_Escape)
		close_handler(fractal);
	else if (keysym == 32)
	{
		fractal->shift_x = 0.0;
		fractal->shift_y = 0.0;
		fractal->zoom = 1.0;
	}
	else if (keysym == 93)
		fractal->iterations_definition += 10;
	else if (keysym == 91)
	{
		if (fractal->iterations_definition > 10)
			fractal->iterations_definition -= 10;
	}
	handle_movement_keys(keysym, fractal);
	handle_color_keys(keysym, fractal);
	handle_zoom_keys(keysym, fractal);
	fractal_render(fractal);
	return (0);
}
