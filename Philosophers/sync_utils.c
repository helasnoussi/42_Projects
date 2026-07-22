/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sync_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 12:13:03 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/24 12:16:21 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	wait_all_threads(t_dinner *dinner)
{
	while (!taker_bool(&dinner->dinner_mutex, &dinner->all_threads_ready))
		;
}

bool	all_threads_running(t_mutex *mutex, long *threads, long philo_nbr)
{
	bool	ret;

	ret = false;
	mutex_handle(mutex, LOCK);
	if (*threads == philo_nbr)
		ret = true;
	mutex_handle(mutex, UNLOCK);
	return (ret);
}

void	increase_long(t_mutex *mutex, long *value)
{
	mutex_handle(mutex, LOCK);
	(*value)++;
	mutex_handle(mutex, UNLOCK);
}

void	re_synchronize_philos(t_philo *philo)
{
	if (philo->dinner->philo_nbr % 2 == 0)
	{
		if (philo->id % 2 == 0)
			philo_usleep(3e4, philo->dinner);
	}
	else
	{
		if (philo->id % 2)
			thinking_fonction(philo, true);
	}
}
