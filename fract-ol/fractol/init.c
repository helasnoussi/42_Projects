/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 15:24:26 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/14 10:25:04 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minilibx-linux/mlx.h"
#include "fractol.h"

static void	events_init(t_fractal *fractal)
{
	mlx_hook(fractal->mlx_window, 2, 1L << 0, key_handler, fractal);
	mlx_hook(fractal->mlx_window, 17, 1L << 17, close_handler, fractal);
	mlx_hook(fractal->mlx_window, 4, 1L << 2, mouse_handler, fractal);
	mlx_hook(fractal->mlx_window, 5, 1L << 3, mouse_release, fractal);
	mlx_hook(fractal->mlx_window, 6, 1L << 6, mouse_move, fractal);
}

void	init_fractal_params(t_fractal *fractal)
{
	fractal->escape_value = 4.0;
	fractal->iterations_definition = 100;
	fractal->shift_x = 0.0;
	fractal->shift_y = 0.0;
	fractal->color_scheme = 0;
	fractal->mouse_x = 0;
	fractal->mouse_y = 0;
	fractal->mouse_pressed = 0;
	fractal->width = WIN_WIDTH;
	fractal->height = WIN_HEIGHT;
	fractal->zoom = 1.0;
}

void	fractal_init(t_fractal *fractal)
{
	data_init(fractal);
	events_init(fractal);
}

void	fractal_destroy(t_fractal *fractal)
{
	mlx_destroy_image(fractal->mlx_connection, fractal->mlx_image);
	mlx_destroy_window(fractal->mlx_connection, fractal->mlx_window);
	mlx_destroy_display(fractal->mlx_connection);
	free(fractal->mlx_connection);
}
