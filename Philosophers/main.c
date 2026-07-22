/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 14:34:14 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/26 16:31:42 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	struct s_dinner	dinner;

	if (argc == 5 || argc == 6)
	{
		parse_dinner(&dinner, argv);
		init(&dinner);
		meal_start(&dinner);
		clean_fonction(&dinner);
	}
	else
	{
		error_exit("Wrong input:\n" GREEN "Correct is ./philo \
5 800 200 200 [5]" RESET);
	}
	return (0);
}
