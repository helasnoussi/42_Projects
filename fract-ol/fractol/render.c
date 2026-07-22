/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 15:34:22 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/14 11:35:14 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

/*                         map()
			0------------------800     -2---------------------+2
*           |                    |      |                     |
*           |                    |      |                     |  1
*       600 |                    |      |                     |  0
*           |                    |      |                     | -1
*           |--------------------|      |---------------------| -2

*           0                   600    -2                    +2
*        MANDELBROT
*         Z = Z^2 + C
*         Z initialy is (0, 0)
*         C is the point on the screen
*         Z is the complex number
*         C is the complex number
*	*     z = z^2 + c-> z1 = c + c

*         JULIA
*         ./fractol julia
*         Z = pixel_point + constant
*/

static void	init_complex_values(t_complex *c, t_complex *z, int x, int y)
{
	c->x = x;
	c->y = y;
	z->x = 0.0;
	z->y = 0.0;
}

static void	set_fractal_coordinates(t_complex *c, t_complex *z,
		t_fractal *fractal)
{
	double	re;
	double	im;

	re = ((double)c->x / fractal->width) * 4.0 * fractal->zoom
		+ fractal->shift_x - 2.0 * fractal->zoom;
	im = ((double)c->y / fractal->height) * 4.0 * fractal->zoom
		+ fractal->shift_y - 2.0 * fractal->zoom;
	if (!ft_strncmp(fractal->name, "julia", 5))
	{
		z->x = re;
		z->y = im;
		c->x = fractal->julia_x;
		c->y = fractal->julia_y;
	}
	else
	{
		c->x = re;
		c->y = im;
		z->x = 0.0;
		z->y = 0.0;
	}
}

static int	calculate_iterations(t_complex c, t_complex z, t_fractal *fractal)
{
	int	i;

	i = 0;
	while (i < fractal->iterations_definition)
	{
		if (!ft_strncmp(fractal->name, "burning_ship", 12))
			z = sum_complex(burning_ship_complex(z), c);
		else
			z = sum_complex(square_complex(z), c);
		if ((z.x * z.x + z.y * z.y) > fractal->escape_value)
			return (i);
		i++;
	}
	return (i);
}

void	handle_pixel(int x, int y, t_fractal *fractal)
{
	t_complex	c;
	t_complex	z;
	int			i;
	int			color;

	init_complex_values(&c, &z, x, y);
	set_fractal_coordinates(&c, &z, fractal);
	i = calculate_iterations(c, z, fractal);
	if (i < fractal->iterations_definition)
	{
		color = get_color(i, fractal->iterations_definition,
				fractal->color_scheme);
		set_pixel_put(x, y, &fractal->img, color);
	}
	else
		set_pixel_put(x, y, &fractal->img, WHITE);
}

/*
 * Actual
 *
 *               -----------800------
 *               |                  |
 *               |                  |
 *            600|                  |
 *               |                  |
 *               |------------------|
 */

// This function is responsible for rendering the fractal by iterating
// over each pixel in the window.

void	fractal_render(t_fractal *fractal)
{
	int	x;
	int	y;

	y = -1;
	while (++y < fractal->height)
	{
		x = -1;
		while (++x < fractal->width)
		{
			handle_pixel(x, y, fractal);
		}
	}
	mlx_put_image_to_window(fractal->mlx_connection, fractal->mlx_window,
		fractal->img.img_ptr, 0, 0);
	fractal->iterations_definition = 50 + (int)(log10(1.0 / fractal->zoom)
			* 20);
}
