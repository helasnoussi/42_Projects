/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_cub.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mapodevi <mapodevi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 15:55:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/26 11:24:47 by mapodevi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <fcntl.h>

static int	parse_color(t_game *game, char *trimmed)
{
	int		r;
	int		g;
	int		b;
	char	*s;

	s = trimmed + skip_spaces(trimmed, 1);
	r = get_rgb_val(&s);
	if (r < 0 || *s != ',')
		return (-1);
	s++;
	g = get_rgb_val(&s);
	if (g < 0 || *s != ',')
		return (-1);
	s++;
	b = get_rgb_val(&s);
	if (b < 0 || *s != '\0')
		return (-1);
	if (trimmed[0] == 'F')
		game->floor_color = (r << 16) | (g << 8) | b;
	else
		game->ceiling_color = (r << 16) | (g << 8) | b;
	return (1);
}

static int	parse_cub_line(t_game *game, char *line, int *state)
{
	char	*trimmed;
	int		i;

	if (!line || line[0] == '\0')
		return (1);
	trimmed = line + skip_spaces(line, 0);
	if (trimmed[0] == '\0' || trimmed[0] == '#')
		return (1);
	i = parse_texture(game, trimmed, state);
	if (i != 0)
		return (i);
	if ((trimmed[0] == 'F' || trimmed[0] == 'C') && (trimmed[1] == ' '
			|| trimmed[1] == '\t'))
	{
		i = 16 + 16 * (trimmed[0] == 'C');
		if (state[2] & i)
			return (print_error_return("Error : duplicated color "
					"definition\n"));
		if (parse_color(game, trimmed) < 0)
			return (print_error_return("Error : invalid color definition\n"));
		state[2] |= i;
		return (1);
	}
	return (print_error_return("Error : invalid element in cub file\n"));
}

static int	update_scan_state(t_game *game, char *line, int i, int *state)
{
	int	start;

	start = skip_spaces(line, 0);
	if (state[0] == -1 && (line[start] == '1' || line[start] == '0'))
		state[0] = i;
	if (state[0] != -1 && line[start])
	{
		if (state[3])
			return (print_error_return("Error : content after map\n"));
		state[1]++;
	}
	else if (state[0] != -1 && !line[start] && state[1] > 0)
		state[3] = 1;
	else if (state[0] == -1)
	{
		if (parse_cub_line(game, line, state) < 0)
			return (-1);
	}
	return (0);
}

static int	scan_file_lines(t_game *game, int fd, int *state)
{
	char	line[512];
	int		i;
	int		status;

	i = 0;
	status = 1;
	while (status > 0)
	{
		status = read_line_fd(fd, line, sizeof(line));
		if (status <= 0)
			break ;
		if (update_scan_state(game, line, i, state) < 0)
			return (-1);
		i++;
	}
	if (status < 0)
		return (-1);
	return (0);
}

int	scan_cub_file(t_game *game, const char *filename, int *map_start,
		int *map_lines)
{
	int		fd;
	int		state[4];

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (ft_putstr_fd("Error : could not open cub file\n", 2), 0);
	state[0] = -1;
	state[1] = 0;
	state[2] = 0;
	state[3] = 0;
	if (scan_file_lines(game, fd, state) < 0)
		return (close(fd), 0);
	close(fd);
	if (state[2] != 63)
		print_missing_elements(state[2]);
	if (state[1] == 0)
		ft_putstr_fd("Error : no map found\n", 2);
	*map_start = state[0];
	*map_lines = state[1];
	return (state[1] > 0 && state[2] == 63);
}
