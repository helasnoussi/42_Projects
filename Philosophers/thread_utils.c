/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 14:34:53 by helsnous         #+#    #+#             */
/*   Updated: 2026/01/24 14:34:53 by helsnous        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	thread_handle_errors(int status, t_opcode opcode)
{
	if (status == 0)
		return ;
	if (EAGAIN == status)
		error_exit("No resources to create another thread");
	else if (EPERM == status)
		error_exit("The caller does not have appropriate permission");
	else if (EINVAL == status && CREATE == opcode)
		error_exit("The value specified by attr is invalid");
	else if (EINVAL == status && (JOIN == opcode || DETACH == opcode))
		error_exit("The value specified by thread is not joinable");
	else if (ESRCH == status)
		error_exit("No thread could be found corresponding \
to that specified by the given thread ID");
	else if (EDEADLK == status)
		error_exit("A deadlock was detected or the value of \
thread specifies the calling thread");
}

void	thread_handle(pthread_t *thread, void *(*start_routine)(void *),
		void *data, t_opcode opcode)
{
	if (CREATE == opcode)
		thread_handle_errors(pthread_create(thread, NULL, start_routine, data),
			opcode);
	else if (JOIN == opcode)
		thread_handle_errors(pthread_join(*thread, NULL), opcode);
	else if (DETACH == opcode)
		thread_handle_errors(pthread_detach(*thread), opcode);
	else
		error_exit("Wrong opcode for thread_handle: \
use <CREATE> <JOIN> <DETACH>");
}
