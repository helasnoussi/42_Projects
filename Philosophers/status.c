/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   status.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 12:12:49 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/26 15:19:08 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	write_status_debug(t_philo_status status, t_philo *philo,
		long elapsed)
{
	if (TAKE_FIRST_FORK == status)
		printf(WHITE "%-6ld" RESET " %d has the first fork\t\t\tn°%d\n",
			elapsed, philo->id, philo->first_fork->fork_id);
	else if (TAKE_SECOND_FORK == status)
		printf(WHITE "%-6ld" RESET " %d has the second fork\t\t\tn°%d\n",
			elapsed, philo->id, philo->second_fork->fork_id);
	else if (EATING == status)
		printf(WHITE "%-6ld" RESET " %d is eating\t\t\t[%ld]\n", elapsed,
			philo->id, philo->counter_meals);
	else if (SLEEPING == status)
		printf(WHITE "%-6ld" RESET " %d is sleeping\n", elapsed, philo->id);
	else if (THINKING == status)
		printf(WHITE "%-6ld" RESET " %d is thinking\n", elapsed, philo->id);
	else if (DIED == status)
		printf(RED "%-6ld" RESET " %d died\n", elapsed, philo->id);
}

static void	write_status_normal(t_philo_status status, t_philo *philo,
		long elapsed)
{
	if (TAKE_FIRST_FORK == status || TAKE_SECOND_FORK == status)
		printf(WHITE "%-6ld" RESET " %d has a fork\n", elapsed, philo->id);
	else if (EATING == status)
		printf(WHITE "%-6ld" RESET " %d is eating\n", elapsed, philo->id);
	else if (SLEEPING == status)
		printf(WHITE "%-6ld" RESET " %d is sleeping\n", elapsed, philo->id);
	else if (THINKING == status)
		printf(WHITE "%-6ld" RESET " %d is thinking\n", elapsed, philo->id);
	else if (DIED == status)
		printf(RED "%-6ld" RESET " %d died\n", elapsed, philo->id);
}

void	write_status(t_philo_status status, t_philo *philo, bool debug)
{
	long	elapsed;

	mutex_handle(&philo->dinner->write_mutex, LOCK);
	elapsed = (gettime(MICROSECOND) - philo->dinner->start_simulation) / 1000L;
	if (end_simulation(philo->dinner) && status != DIED)
	{
		mutex_handle(&philo->dinner->write_mutex, UNLOCK);
		return ;
	}
	if (debug)
		write_status_debug(status, philo, elapsed);
	else
		write_status_normal(status, philo, elapsed);
	mutex_handle(&philo->dinner->write_mutex, UNLOCK);
}
