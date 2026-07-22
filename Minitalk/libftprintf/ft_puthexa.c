/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthexa.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 08:56:25 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/22 12:51:32 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthexa(unsigned long n, char caps)
{
	int		len;
	char	*base;

	len = 0;
	if (caps == 'X')
		base = "0123456789ABCDEF";
	else
		base = "0123456789abcdef";
	if (n >= 16)
	{
		len += ft_puthexa(n / 16, caps);
	}
	len += ft_putchar(base[n % 16]);
	return (len);
}
