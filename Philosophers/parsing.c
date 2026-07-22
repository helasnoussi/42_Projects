/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 14:34:24 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/24 16:02:50 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

static int	is_space(char c)
{
	return ((c >= 9 && c <= 13) || c == 32);
}

static const char	*valid_input(const char *str)
{
	int			len;
	const char	*number;

	len = 0;
	while (is_space(*str))
		++str;
	if (*str == '+')
		++str;
	else if (*str == '-')
		error_exit("Accept only positive numbers");
	if (!is_digit(*str))
		error_exit("It is not a correct digit");
	number = str;
	while (is_digit(*str++))
		++len;
	if (len > 10)
		error_exit("The number is big, INT_MAX is the limit");
	return (number);
}

static long	ft_atol(const char *str)
{
	long	num;

	num = 0;
	str = valid_input(str);
	while (is_digit(*str))
		num = (num * 10) + (*str++ - '0');
	if (num > INT_MAX)
		error_exit("The number is big, INT_MAX is the limit");
	return (num);
}

void	parse_dinner(struct s_dinner *dinner, char **argv)
{
	dinner->philo_nbr = ft_atol(argv[1]);
	dinner->time_to_die = ft_atol(argv[2]) * 1e3;
	dinner->time_to_eat = ft_atol(argv[3]) * 1e3;
	dinner->time_to_sleep = ft_atol(argv[4]) * 1e3;
	if (dinner->time_to_die < 6e4 || dinner->time_to_eat < 6e4
		|| dinner->time_to_sleep <= 6e4)
		error_exit("Use timestamps over than 60ms");
	if (argv[5])
		dinner->nbr_limit_meals = ft_atol(argv[5]);
	else
		dinner->nbr_limit_meals = -1;
}
