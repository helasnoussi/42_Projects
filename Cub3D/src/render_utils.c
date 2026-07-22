/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:40:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/02/25 13:11:04 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

t_img	*select_wall_texture(t_game *game, t_ray *r)
{
	if (r->hit_door && !r->door_open)
		return (&game->tex_door);
	return (choose_texture(game, r->side));
}

void	calc_tex_xy(t_game *game, t_ray *r, t_img *tex, t_tex_calc *calc)
{
	calc->tex_x = (int)(r->wall_x * tex->w);
	if (calc->tex_x >= tex->w)
		calc->tex_x = tex->w - 1;
	calc->tex_y = (calc->y - (game->height - calc->wall_h) / 2) * tex->h
		/ calc->wall_h;
	if (calc->tex_y >= tex->h)
		calc->tex_y = tex->h - 1;
	if (calc->tex_y < 0)
		calc->tex_y = 0;
}
