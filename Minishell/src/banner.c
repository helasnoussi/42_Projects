/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   banner.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/09 17:41:04 by helsnous          #+#    #+#             */
/*   Updated: 2026/01/10 12:05:58 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include <unistd.h>

void	print_banner(void)
{
	const char	*blue = "\033[34m";
	const char	*reset = "\033[0m";

	if (isatty(1))
		ft_putstr_fd((char *)blue, 1);
	ft_putstr_fd("     __  ____      _     __       ____\n", 1);
	ft_putstr_fd("    /  |/  (_)__  (_)__ / /  ___ / / /\n", 1);
	ft_putstr_fd("   / /|_/ / / _ \\/ (_-</ _ \\/ -_) / / \n", 1);
	ft_putstr_fd("  /_/  /_/_/_//_/_/___/_//_/\\__/_/_/  \n", 1);
	ft_putstr_fd("                                    \n\n", 1);
	if (isatty(1))
		ft_putstr_fd((char *)reset, 1);
}
