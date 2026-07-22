/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eating.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 14:34:53 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/27 11:51:41 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	eating(t_philo *philo)
{
	mutex_handle(&philo->first_fork->fork, LOCK);
	write_status(TAKE_FIRST_FORK, philo, DEBUG_MODE);
	mutex_handle(&philo->second_fork->fork, LOCK);
	write_status(TAKE_SECOND_FORK, philo, DEBUG_MODE);
	if (end_simulation(philo->dinner))
	{
		mutex_handle(&philo->second_fork->fork, UNLOCK);
		mutex_handle(&philo->first_fork->fork, UNLOCK);
		return ;
	}
	let_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MICROSECOND));
	philo->counter_meals++;
	write_status(EATING, philo, DEBUG_MODE);
	philo_usleep(philo->dinner->time_to_eat, philo->dinner);
	if (philo->dinner->nbr_limit_meals > 0
		&& philo->counter_meals == philo->dinner->nbr_limit_meals)
		let_bool(&philo->philo_mutex, &philo->full, true);
	mutex_handle(&philo->second_fork->fork, UNLOCK);
	mutex_handle(&philo->first_fork->fork, UNLOCK);
}

void	*meal_simulation(void *data)
{
	t_philo	*philo;
	long	delay;

	philo = (t_philo *)data;
	wait_all_threads(philo->dinner);
	delay = (philo->dinner->time_to_eat * (philo->id - 1))
		/ philo->dinner->philo_nbr;
	philo_usleep(delay, philo->dinner);
	let_long(&philo->philo_mutex, &philo->last_meal_time, gettime(MICROSECOND));
	increase_long(&philo->dinner->dinner_mutex,
		&philo->dinner->threads_running_nbr);
	while (!end_simulation(philo->dinner))
	{
		if (taker_bool(&philo->philo_mutex, &philo->full))
			break ;
		eating(philo);
		write_status(SLEEPING, philo, DEBUG_MODE);
		philo_usleep(philo->dinner->time_to_sleep, philo->dinner);
		thinking_fonction(philo, false);
	}
	return (NULL);
}

void	*solo_simulation(void *data)
{
	t_philo	*philo;

	philo = (t_philo *)data;
	wait_all_threads(philo->dinner);
	increase_long(&philo->dinner->dinner_mutex,
		&philo->dinner->threads_running_nbr);
	mutex_handle(&philo->first_fork->fork, LOCK);
	write_status(TAKE_FIRST_FORK, philo, DEBUG_MODE);
	while (!end_simulation(philo->dinner))
		usleep(200);
	mutex_handle(&philo->first_fork->fork, UNLOCK);
	return (NULL);
}
