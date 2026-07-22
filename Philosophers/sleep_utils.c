/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sleep_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 15:00:00 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/26 15:19:30 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	smart_sleep(long remaining, long start, long usec)
{
	if (remaining > 3000)
		usleep(200);
	else if (remaining > 1000)
		usleep(20);
	else if (remaining > 200)
		usleep(5);
	else if (remaining > 50)
		usleep(1);
	else
	{
		while (gettime(MICROSECOND) - start < usec)
			;
	}
}
