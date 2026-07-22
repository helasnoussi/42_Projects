/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mapodevi <mapodevi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/15 13:58:36 by helsnous          #+#    #+#             */
/*   Updated: 2026/03/16 21:13:20 by mapodevi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	get_rgb_val(char **s)
{
	int	val;
	int	digits;

	while (**s == ' ' || (**s >= 9 && **s <= 13))
		(*s)++;
	digits = 0;
	val = 0;
	while (**s >= '0' && **s <= '9')
	{
		val = val * 10 + (**s - '0');
		(*s)++;
		digits++;
		if (val > 255)
			return (-1);
	}
	if (digits == 0)
		return (-1);
	while (**s == ' ' || (**s >= 9 && **s <= 13))
		(*s)++;
	return (val);
}

void	print_missing_elements(int state)
{
	ft_putstr_fd("Error : missing definition for:", 2);
	if (!(state & 1))
		ft_putstr_fd(" NO", 2);
	if (!(state & 2))
		ft_putstr_fd(" SO", 2);
	if (!(state & 4))
		ft_putstr_fd(" WE", 2);
	if (!(state & 8))
		ft_putstr_fd(" EA", 2);
	if (!(state & 16))
		ft_putstr_fd(" F", 2);
	if (!(state & 32))
		ft_putstr_fd(" C", 2);
	ft_putstr_fd("\n", 2);
}
