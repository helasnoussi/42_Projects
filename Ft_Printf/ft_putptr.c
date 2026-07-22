/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 21:27:31 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/22 11:53:22 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putptr(void *ptr)
{
	int	len;

	len = 0;
	if (ptr == NULL)
		return (write(1, "(nil)", 5));
	else
	{
		len += write(1, "0x", 2);
		len += ft_puthexa((unsigned long long)ptr, 0);
	}
	return (len);
}
