/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 12:12:25 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/26 15:18:54 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static bool	philo_died(t_philo *philo)
{
	long	elapsed;
	long	time_to_die;

	if (taker_bool(&philo->philo_mutex, &philo->full))
		return (false);
	elapsed = gettime(MICROSECOND) - taker_long(&philo->philo_mutex,
			&philo->last_meal_time);
	time_to_die = philo->dinner->time_to_die;
	if (elapsed >= time_to_die)
		return (true);
	return (false);
}

static bool	all_philos_full(t_dinner *dinner)
{
	int	i;
	int	full_count;

	i = 0;
	full_count = 0;
	while (i < dinner->philo_nbr)
	{
		if (taker_bool(&dinner->philos[i].philo_mutex, &dinner->philos[i].full))
			full_count++;
		i++;
	}
	return (full_count == dinner->philo_nbr);
}

static bool	check_philo_states(t_dinner *dinner)
{
	int	i;

	i = 0;
	while (i < dinner->philo_nbr && !end_simulation(dinner))
	{
		if (philo_died(dinner->philos + i))
		{
			let_bool(&dinner->dinner_mutex, &dinner->end_simulation, true);
			write_status(DIED, dinner->philos + i, DEBUG_MODE);
			return (true);
		}
		i++;
	}
	if (dinner->nbr_limit_meals > 0 && all_philos_full(dinner))
	{
		let_bool(&dinner->dinner_mutex, &dinner->end_simulation, true);
		return (true);
	}
	return (false);
}

void	*monitor_routine(void *data)
{
	t_dinner	*dinner;

	dinner = (t_dinner *)data;
	while (!all_threads_running(&dinner->dinner_mutex,
			&dinner->threads_running_nbr, dinner->philo_nbr))
		usleep(100);
	while (!end_simulation(dinner))
	{
		if (check_philo_states(dinner))
			return (NULL);
		usleep(10);
	}
	return (NULL);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	wait_all_threads(philo->dinner);
	if (philo->dinner->philo_nbr == 1)
	{
		mutex_handle(&philo->first_fork->fork, LOCK);
		write_status(TAKE_FIRST_FORK, philo, DEBUG_MODE);
		philo_usleep(philo->dinner->time_to_die, philo->dinner);
		mutex_handle(&philo->first_fork->fork, UNLOCK);
		return (NULL);
	}
	if (philo->id % 2 == 0)
		philo_usleep(philo->dinner->time_to_eat / 2, philo->dinner);
	while (!end_simulation(philo->dinner))
	{
		eating(philo);
		write_status(SLEEPING, philo, DEBUG_MODE);
		philo_usleep(philo->dinner->time_to_sleep, philo->dinner);
		write_status(THINKING, philo, DEBUG_MODE);
	}
	return (NULL);
}
