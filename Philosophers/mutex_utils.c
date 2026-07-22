/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mutex_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 14:34:53 by helsnous         #+#    #+#             */
/*   Updated: 2026/01/24 14:34:53 by helsnous        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	mutex_error(int status, t_opcode opcode)
{
	if (status == 0)
		return ;
	if (EINVAL == status && (LOCK == opcode || UNLOCK == opcode))
		error_exit("The value specified by mutex is invalid");
	else if (EINVAL == status && INIT == opcode)
		error_exit("The value specified by attr is invalid");
	else if (EDEADLK == status)
		error_exit("A deadlock would occur if the thread \
blocked is waiting for mutex");
	else if (EPERM == status)
		error_exit("The current thread does not hold a lock on mutex");
	else if (ENOMEM == status)
		error_exit("The process cannot allocate enagh memory \
to create another mutex");
	else if (EBUSY == status)
		error_exit("Mutex is locked");
}

void	mutex_handle(t_mutex *mutex, t_opcode opcode)
{
	if (LOCK == opcode)
		mutex_error(pthread_mutex_lock(mutex), opcode);
	else if (UNLOCK == opcode)
		pthread_mutex_unlock(mutex);
	else if (INIT == opcode)
		pthread_mutex_init(mutex, NULL);
	else if (DESTROY == opcode)
		pthread_mutex_destroy(mutex);
	else
		error_exit("Wrong opcode for mutex");
}
