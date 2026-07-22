/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/23 15:00:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/02/25 10:28:21 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	check_door_hit(t_game *game, t_ray *r)
{
	int	i;
	int	mx;
	int	my;

	i = 0;
	mx = r->mx;
	my = r->my;
	while (i < game->num_doors)
	{
		if ((int)(game->doors[i].x / TILE_SIZE) == mx && (int)(game->doors[i].y
				/ TILE_SIZE) == my)
		{
			r->hit_door = 1;
			r->door_index = i;
			r->door_open = game->doors[i].open;
			if (!game->doors[i].open)
				return (1);
		}
		i++;
	}
	return (0);
}

void	calc_hit_info(t_ray *r, double angle, double player_angle)
{
	double	dist;
	double	correction;
	double	wall_pos;

	correction = cos(angle - player_angle);
	if (r->side == 2 || r->side == 3)
	{
		dist = (r->mx - r->px + (1 - r->step_x) / 2) / r->dx;
		wall_pos = r->py + dist * r->dy;
		dist = dist * 64 * correction;
	}
	else
	{
		dist = (r->my - r->py + (1 - r->step_y) / 2) / r->dy;
		wall_pos = r->px + dist * r->dx;
		dist = dist * 64 * correction;
	}
	r->wall_x = wall_pos - floor(wall_pos);
	if (r->wall_x >= 1.0)
		r->wall_x = 0.999;
	if (r->wall_x < 0.0)
		r->wall_x = 0.0;
	if (dist < 1)
		dist = 1;
	r->dist = dist;
}

void	dda_loop(t_game *game, t_ray *r)
{
	r->hit_door = 0;
	while (!is_wall_cell(game, r->mx, r->my))
	{
		if (check_door_hit(game, r))
			break ;
		if (r->side_x < r->side_y)
		{
			r->side_x += r->delta_x;
			r->mx += r->step_x;
			if (r->step_x > 0)
				r->side = 2;
			else
				r->side = 3;
		}
		else
		{
			r->side_y += r->delta_y;
			r->my += r->step_y;
			if (r->step_y > 0)
				r->side = 1;
			else
				r->side = 0;
		}
	}
}

void	init_step(t_ray *r)
{
	if (r->dx < 0)
		r->step_x = -1;
	else
		r->step_x = 1;
	if (r->dy < 0)
		r->step_y = -1;
	else
		r->step_y = 1;
	if (r->step_x > 0)
		r->side_x = (r->mx + 1.0 - r->px) * r->delta_x;
	else
		r->side_x = (r->px - r->mx) * r->delta_x;
	if (r->step_y > 0)
		r->side_y = (r->my + 1.0 - r->py) * r->delta_y;
	else
		r->side_y = (r->py - r->my) * r->delta_y;
}

void	init_ray(t_ray *r, t_game *game, double angle)
{
	r->px = game->player.x / 64.0;
	r->py = game->player.y / 64.0;
	r->dx = cos(angle);
	r->dy = sin(angle);
	r->mx = (int)r->px;
	r->my = (int)r->py;
	r->side = 0;
	if (r->dx == 0)
		r->delta_x = 1e30;
	else
		r->delta_x = fabs(1.0 / r->dx);
	if (r->dy == 0)
		r->delta_y = 1e30;
	else
		r->delta_y = fabs(1.0 / r->dy);
}
