/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   math_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 16:36:34 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/14 11:20:08 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"
#include <math.h>

double	map(int value, double min, double max, int screen_size)
{
	return (min + ((double)value / (double)screen_size) * (max - min));
}

t_complex	sum_complex(t_complex z1, t_complex z2)
{
	t_complex	result;

	result.x = z1.x + z2.x;
	result.y = z1.y + z2.y;
	return (result);
}

t_complex	square_complex(t_complex z)
{
	t_complex	result;

	result.x = z.x * z.x - z.y * z.y;
	result.y = 2 * z.x * z.y;
	return (result);
}

t_complex	burning_ship_complex(t_complex z)
{
	t_complex	result;
	double		abs_x;
	double		abs_y;

	abs_x = z.x;
	if (abs_x < 0)
		abs_x = -abs_x;
	abs_y = z.y;
	if (abs_y < 0)
		abs_y = -abs_y;
	result.x = abs_x * abs_x - abs_y * abs_y;
	result.y = 2 * abs_x * abs_y;
	return (result);
}
