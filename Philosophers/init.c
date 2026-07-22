/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 16:07:39 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/24 17:11:39 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	assign_forks(t_philo *philo, t_fork *forks, int philo_pos)
{
	int	philo_nbr;

	philo_nbr = philo->dinner->philo_nbr;
	philo->first_fork = &forks[philo_pos];
	philo->second_fork = &forks[(philo_pos + 1) % philo_nbr];
	if (philo->id % 2 == 0)
	{
		philo->first_fork = &forks[(philo_pos + 1) % philo_nbr];
		philo->second_fork = &forks[philo_pos];
	}
}

static void	philo_init(t_dinner *dinner)
{
	t_philo	*philo;
	int		i;

	i = 0;
	while (i < dinner->philo_nbr)
	{
		philo = dinner->philos + i;
		philo->id = i + 1;
		philo->full = false;
		philo->counter_meals = 0;
		philo->last_meal_time = gettime(MILLISECOND);
		philo->dinner = dinner;
		mutex_handle(&philo->philo_mutex, INIT);
		assign_forks(philo, dinner->forks, i);
		i++;
	}
}

void	init(struct s_dinner *dinner)
{
	int	i;

	i = 0;
	dinner->end_simulation = false;
	dinner->all_threads_ready = false;
	dinner->threads_running_nbr = 0;
	dinner->philos = philo_malloc(sizeof(t_philo) * dinner->philo_nbr);
	mutex_handle(&dinner->dinner_mutex, INIT);
	mutex_handle(&dinner->write_mutex, INIT);
	dinner->forks = philo_malloc(sizeof(t_fork) * dinner->philo_nbr);
	while (i < dinner->philo_nbr)
	{
		mutex_handle(&dinner->forks[i].fork, INIT);
		dinner->forks[i].fork_id = i;
		i++;
	}
	philo_init(dinner);
}

void	clean(struct s_dinner *dinner)
{
	int	i;

	i = 0;
	while (i < dinner->philo_nbr)
	{
		mutex_handle(&dinner->forks[i].fork, DESTROY);
		mutex_handle(&dinner->philos[i].philo_mutex, DESTROY);
		++i;
	}
	mutex_handle(&dinner->dinner_mutex, DESTROY);
	mutex_handle(&dinner->write_mutex, DESTROY);
	free(dinner->forks);
	free(dinner->philos);
}
