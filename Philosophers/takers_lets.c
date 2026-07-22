/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   takers_lets.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 12:13:21 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/26 17:29:46 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

// avoid writing lock and unlock fonctions safe no races
void	let_bool(t_mutex *mutex, bool *dest, bool value)
{
	mutex_handle(mutex, LOCK);
	*dest = value;
	mutex_handle(mutex, UNLOCK);
}

bool	taker_bool(t_mutex *mutex, bool *value)
{
	bool	ret;

	mutex_handle(mutex, LOCK);
	ret = *value;
	mutex_handle(mutex, UNLOCK);
	return (ret);
}

long	taker_long(t_mutex *mutex, long *value)
{
	long	ret;

	mutex_handle(mutex, LOCK);
	ret = *value;
	mutex_handle(mutex, UNLOCK);
	return (ret);
}

void	let_long(t_mutex *mutex, long *dest, long value)
{
	mutex_handle(mutex, LOCK);
	*dest = value;
	mutex_handle(mutex, UNLOCK);
}

bool	end_simulation(t_dinner *dinner)
{
	return (taker_bool(&dinner->dinner_mutex, &dinner->end_simulation));
}
