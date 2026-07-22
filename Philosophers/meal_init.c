/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   meal_init.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 14:34:53 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/24 14:34:53 by helsnous        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

extern void	*monitor_routine(void *data);
extern void	*meal_simulation(void *data);
extern void	*solo_simulation(void *data);

static void	init_philos_meal_time(t_dinner *dinner)
{
	int	i;

	i = 0;
	while (i < dinner->philo_nbr)
	{
		let_long(&dinner->philos[i].philo_mutex,
			&dinner->philos[i].last_meal_time, dinner->start_simulation);
		i++;
	}
}

static void	create_threads(t_dinner *dinner)
{
	int	i;

	if (dinner->philo_nbr == 1)
	{
		thread_handle(&dinner->philos[0].thread_id, solo_simulation,
			&dinner->philos[0], CREATE);
	}
	else
	{
		i = 0;
		while (i < dinner->philo_nbr)
		{
			thread_handle(&dinner->philos[i].thread_id, meal_simulation,
				&dinner->philos[i], CREATE);
			i++;
		}
	}
	thread_handle(&dinner->monitor, monitor_routine, dinner, CREATE);
}

static void	join_threads(t_dinner *dinner)
{
	int	i;

	i = 0;
	while (i < dinner->philo_nbr)
	{
		thread_handle(&dinner->philos[i].thread_id, NULL, NULL, JOIN);
		i++;
	}
	thread_handle(&dinner->monitor, NULL, NULL, JOIN);
}

void	meal_start(t_dinner *dinner)
{
	if (dinner->philo_nbr <= 0)
		return ;
	dinner->start_simulation = gettime(MICROSECOND);
	init_philos_meal_time(dinner);
	create_threads(dinner);
	let_bool(&dinner->dinner_mutex, &dinner->all_threads_ready, true);
	join_threads(dinner);
	let_bool(&dinner->dinner_mutex, &dinner->end_simulation, true);
}
