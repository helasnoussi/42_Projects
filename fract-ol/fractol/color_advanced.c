/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_advanced.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 19:10:00 by helsnous          #+#    #+#             */
/*   Updated: 2025/08/12 19:08:46 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"
#include <math.h>

static int	get_color_scheme_4(double t)
{
	int	r;
	int	g;
	int	b;

	r = (int)(255 * (0.8 + 0.2 * sin(t * 20)));
	g = (int)(255 * (t * 0.7 + 0.3 * cos(t * 18)));
	b = (int)(255 * (0.1 + 0.4 * sin(t * 25)));
	return ((r << 16) | (g << 8) | b);
}

static int	get_color_scheme_5(double t)
{
	int	r;
	int	g;
	int	b;

	r = (int)(255 * (0.4 + 0.6 * cos(t * 12)));
	g = (int)(255 * (0.1 + 0.3 * sin(t * 8)));
	b = (int)(255 * (0.7 + 0.3 * sin(t * 16)));
	return ((r << 16) | (g << 8) | b);
}

static int	get_color_scheme_6(double t)
{
	int	r;
	int	g;
	int	b;

	r = (int)(255 * (0.5 + 0.5 * sin(t * 14 + cos(t * 8))));
	g = (int)(255 * (0.6 + 0.4 * cos(t * 11)));
	b = (int)(255 * (0.2 + 0.3 * sin(t * 22)));
	return ((r << 16) | (g << 8) | b);
}

static int	get_color_scheme_7(double t)
{
	int	r;
	int	g;
	int	b;

	r = (int)(255 * (0.3 + 0.7 * sin(t * 7 + cos(t * 5))));
	g = (int)(255 * (0.5 + 0.5 * cos(t * 9 + sin(t * 7))));
	b = (int)(255 * (0.8 + 0.2 * sin(t * 13)));
	return ((r << 16) | (g << 8) | b);
}

int	get_color_advanced(double t, int scheme)
{
	if (scheme == 4)
		return (get_color_scheme_4(t));
	else if (scheme == 5)
		return (get_color_scheme_5(t));
	else if (scheme == 6)
		return (get_color_scheme_6(t));
	else if (scheme == 7)
		return (get_color_scheme_7(t));
	else
		return (WHITE);
}
