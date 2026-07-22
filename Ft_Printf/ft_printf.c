/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/19 08:16:23 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/22 11:40:22 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		count;

	count = 0;
	i = 0;
	va_start(args, format);
	if (!format)
		return (-1);
	while (format[i])
	{
		if (format[i] == '%' && format[i + 1])
			count += ft_format(format[++i], args);
		else
			count += ft_putchar(format[i]);
		i++;
	}
	va_end(args);
	return (count);
}

/*int	main(void)
{
	ft_printf("Char: %c, Int: %d, Hex: %x, Ptr: %p, %%\n", 'A', 123, 255, main);
	return (0);
	printf("Char: %c, Int: %d, Hex: %x, Ptr: %p, %%\n", 'A', 123, 255, main);
	return (0);
}*/
