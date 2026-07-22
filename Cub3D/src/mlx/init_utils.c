/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mapodevi <mapodevi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 17:10:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/26 11:24:30 by mapodevi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char	*ft_strdup(const char *s)
{
	int		i;
	int		len;
	char	*dup;

	i = 0;
	dup = 0;
	len = ft_strlen(s);
	dup = malloc(sizeof(char) * (len + 1));
	if (!dup)
		return (NULL);
	while (s[i] && s[i] != '\n')
	{
		dup[i] = s[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

int	init_mlx(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
	{
		free_all(game);
		return (1);
	}
	game->win = mlx_new_window(game->mlx, game->width, game->height, "cub3D");
	if (!game->win)
	{
		free_all(game);
		return (1);
	}
	return (0);
}

int	init_frame(t_game *game)
{
	game->frame.img = mlx_new_image(game->mlx, game->width, game->height);
	if (!game->frame.img)
		return (1);
	game->frame.addr = mlx_get_data_addr(game->frame.img, &game->frame.bpp,
			&game->frame.line_len, &game->frame.endian);
	if (!game->frame.addr)
		return (1);
	game->frame.w = game->width;
	game->frame.h = game->height;
	return (0);
}

int	init_assets(t_game *game, const char *cub_file)
{
	game->player.x = 0;
	game->player.y = 0;
	game->player.angle = 0;
	if (init_map(game, cub_file) != 0)
		return (1);
	if (place_player_on_open(game) != 0)
	{
		ft_putstr_fd("Error: map must contain exactly one player spawn\n", 2);
		free_all(game);
		return (1);
	}
	if (load_textures(game) != 0)
	{
		ft_putstr_fd("Error: failed to load textures\n", 2);
		free_all(game);
		return (1);
	}
	load_sprites(game);
	load_doors(game);
	return (0);
}
