/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 19:10:00 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/12 19:08:44 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"
#include <math.h>

static int	get_color_scheme_0(double t)
{
	int	r;
	int	g;
	int	b;

	r = (int)(128 + 127 * sin(t * 6.28 + 0));
	g = (int)(128 + 127 * sin(t * 6.28 + 2.09));
	b = (int)(128 + 127 * sin(t * 6.28 + 4.18));
	return ((r << 16) | (g << 8) | b);
}

static int	get_color_scheme_1(double t)
{
	int	r;
	int	g;
	int	b;

	r = (int)(255 * (0.5 + 0.5 * sin(t * 15)));
	g = (int)(255 * (0.5 + 0.5 * cos(t * 10)));
	b = (int)(255 * (0.5 + 0.5 * sin(t * 20 + 1.57)));
	return ((r << 16) | (g << 8) | b);
}

static int	get_color_scheme_2(double t)
{
	int	r;
	int	g;
	int	b;

	r = (int)(255 * (0.5 + 0.5 * sin(t * 8 + sin(t * 12))));
	g = (int)(255 * (0.5 + 0.5 * cos(t * 6)));
	b = (int)(255 * (0.5 + 0.5 * sin(t * 10)));
	return ((r << 16) | (g << 8) | b);
}

static int	get_color_scheme_3(double t)
{
	int	r;
	int	g;
	int	b;

	r = (int)(255 * (0.7 * t + 0.3 * sin(t * 25)));
	g = (int)(255 * (0.3 + 0.7 * cos(t * 15)));
	b = (int)(255 * (0.8 - 0.5 * t + 0.3 * sin(t * 30)));
	return ((r << 16) | (g << 8) | b);
}

int	get_color(int iteration, int max_iter, int color_scheme)
{
	double	t;
	int		scheme;

	if (iteration == max_iter)
		return (BLACK);
	t = (double)iteration / max_iter;
	scheme = color_scheme % 8;
	if (scheme == 0)
		return (get_color_scheme_0(t));
	else if (scheme == 1)
		return (get_color_scheme_1(t));
	else if (scheme == 2)
		return (get_color_scheme_2(t));
	else if (scheme == 3)
		return (get_color_scheme_3(t));
	else if (scheme >= 4 && scheme <= 7)
		return (get_color_advanced(t, scheme));
	else
		return (WHITE);
}
