/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   meal.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 12:12:12 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/24 18:57:45 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	thinking_fonction(t_philo *philo, bool before_simulation)
{
	long	t_eat;
	long	t_sleep;
	long	t_think;

	if (!before_simulation)
		write_status(THINKING, philo, DEBUG_MODE);
	if (philo->dinner->philo_nbr % 2 == 0)
		return ;
	t_eat = philo->dinner->time_to_eat;
	t_sleep = philo->dinner->time_to_sleep;
	t_think = (t_eat * 2) - t_sleep;
	if (t_think < 0)
		t_think = 0;
	if (t_think < t_eat)
		t_think = t_eat;
	philo_usleep(t_think * 0.42, philo->dinner);
}

void	*one_philo(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	wait_all_threads(philo->dinner);
	increase_long(&philo->dinner->dinner_mutex,
		&philo->dinner->threads_running_nbr);
	write_status(TAKE_FIRST_FORK, philo, DEBUG_MODE);
	while (!end_simulation(philo->dinner))
		usleep(200);
	return (NULL);
}
