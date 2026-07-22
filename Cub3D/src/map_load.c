/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_load.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 15:55:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/13 12:18:14 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <fcntl.h>

char		**alloc_map(int map_lines);
void		free_map(char **map, int count);
int			free_and_fail(char **map, int count);
int			scan_cub_file(t_game *game, const char *filename, int *map_start,
				int *map_lines);

static int	is_cell_valid(char **map, int y, int x, int height)
{
	int	width;

	if (y < 0 || y >= height)
		return (0);
	width = ft_strlen(map[y]);
	if (x < 0 || x >= width)
		return (0);
	if (map[y][x] == ' ' || map[y][x] == '\0')
		return (0);
	return (1);
}

static int	is_closed(char **map, int height)
{
	int	y;
	int	x;

	y = 0;
	while (y < height)
	{
		x = 0;
		while (map[y][x])
		{
			if (!ft_strchr("012NSEWD ", map[y][x]))
				return (2);
			if (ft_strchr("02NSEWD", map[y][x]))
			{
				if (!is_cell_valid(map, y - 1, x, height)
					|| !is_cell_valid(map, y + 1, x, height)
					|| !is_cell_valid(map, y, x - 1, height)
					|| !is_cell_valid(map, y, x + 1, height))
					return (0);
			}
			x++;
		}
		y++;
	}
	return (1);
}

static int	read_map_lines(int fd, int map_start, int map_lines, char **map)
{
	char	line[512];
	int		i;
	int		map_i;
	int		status;

	i = 0;
	map_i = 0;
	status = 1;
	while (status > 0 && map_i < map_lines)
	{
		status = read_line_fd(fd, line, sizeof(line));
		if (status <= 0)
			break ;
		if (i++ >= map_start)
		{
			if (line[skip_spaces(line, 0)] == '\0')
				continue ;
			map[map_i] = ft_strdup(line);
			if (!map[map_i])
				break ;
			map_i++;
		}
	}
	map[map_i] = NULL;
	return (map_i);
}

static int	fill_map(const char *filename, int map_start, int map_lines,
		char ***out_map)
{
	int		fd;
	char	**map;
	int		filled;
	int		closed;

	map = alloc_map(map_lines);
	if (!map)
		return (ft_putstr_fd("Error: failed to parse cub file\n", 2), 0);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (ft_putstr_fd("Error: failed to parse cub file\n", 2),
			free_and_fail(map, 0));
	filled = read_map_lines(fd, map_start, map_lines, map);
	close(fd);
	if (filled != map_lines)
		return (ft_putstr_fd("Error: incomplete map data\n", 2),
			free_and_fail(map, filled));
	closed = is_closed(map, filled);
	if (closed == 0)
		return (ft_putstr_fd("Error: Map is not closed/surrounded by walls\n",
				2), free_and_fail(map, filled));
	else if (closed == 2)
		return (ft_putstr_fd("Error: Invalid element in map\n", 2),
			free_and_fail(map, filled));
	return (*out_map = map, 1);
}

int	parse_cub_file(t_game *game, const char *filename, char ***out_map)
{
	int	map_start;
	int	map_lines;

	if (!scan_cub_file(game, filename, &map_start, &map_lines))
	{
		free_all(game);
		return (0);
	}
	return (fill_map(filename, map_start, map_lines, out_map));
}
