/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 14:34:53 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/26 15:19:37 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	gettime(t_time_code time_code)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL))
		error_exit("Gettimeofday fail");
	if (SECOND == time_code)
		return (tv.tv_sec);
	else if (MILLISECOND == time_code)
		return ((tv.tv_sec * 1000L) + (tv.tv_usec / 1000L));
	else if (MICROSECOND == time_code)
		return ((tv.tv_sec * 1000000L) + tv.tv_usec);
	else
		error_exit("Wrong input to gettime");
	return (0);
}

void	philo_usleep(long usec, t_dinner *dinner)
{
	long	start;
	long	elapsed;
	long	remaining;

	start = gettime(MICROSECOND);
	while (gettime(MICROSECOND) - start < usec)
	{
		if (end_simulation(dinner))
			break ;
		elapsed = gettime(MICROSECOND) - start;
		remaining = usec - elapsed;
		smart_sleep(remaining, start, usec);
	}
}

void	clean_fonction(t_dinner *dinner)
{
	t_philo	*philo;
	int		i;

	i = 0;
	while (i < dinner->philo_nbr)
	{
		philo = dinner->philos + i;
		mutex_handle(&philo->philo_mutex, DESTROY);
		i++;
	}
	mutex_handle(&dinner->dinner_mutex, DESTROY);
	free(dinner->forks);
	free(dinner->philos);
}

void	error_exit(const char *error)
{
	printf(RED "%s\n" RESET, error);
	exit(EXIT_FAILURE);
}

void	*philo_malloc(size_t bytes)
{
	void	*ret;

	ret = malloc(bytes);
	if (ret == NULL)
		error_exit("Error with the malloc");
	return (ret);
}
