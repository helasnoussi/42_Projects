/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 10:30:00 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/13 10:27:51 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minilibx-linux/mlx.h"
#include "fractol.h"

void	malloc_error(void)
{
	perror("Memory allocation error");
	exit(EXIT_FAILURE);
}

void	init_mlx_connection(t_fractal *fractal)
{
	fractal->mlx_connection = mlx_init();
	if (fractal->mlx_connection == NULL)
		malloc_error();
}

void	init_mlx_window(t_fractal *fractal)
{
	fractal->mlx_window = mlx_new_window(fractal->mlx_connection, WIN_WIDTH,
			WIN_HEIGHT, fractal->name);
	if (fractal->mlx_window == NULL)
	{
		mlx_destroy_display(fractal->mlx_connection);
		free(fractal->mlx_connection);
		malloc_error();
	}
}

void	init_mlx_image(t_fractal *fractal)
{
	fractal->mlx_image = mlx_new_image(fractal->mlx_connection, WIN_WIDTH,
			WIN_HEIGHT);
	if (fractal->mlx_image == NULL)
	{
		mlx_destroy_window(fractal->mlx_connection, fractal->mlx_window);
		mlx_destroy_display(fractal->mlx_connection);
		free(fractal->mlx_connection);
		malloc_error();
	}
	fractal->img.img_ptr = fractal->mlx_image;
	fractal->img.pixels_ptr = mlx_get_data_addr(fractal->mlx_image,
			&fractal->img.bpp, &fractal->img.size_line, &fractal->img.endian);
}

void	data_init(t_fractal *fractal)
{
	init_fractal_params(fractal);
	init_mlx_connection(fractal);
	init_mlx_window(fractal);
	init_mlx_image(fractal);
}
