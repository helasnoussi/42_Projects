/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helsnous <helsnous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 11:38:08 by helsnous          #+#    #+#             */
/*   Updated: 2025/05/22 12:40:34 by helsnous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

int		ft_printf(const char *format, ...);
int		ft_format(char c, va_list args);
int		ft_putnbr(int n);
int		ft_putstr(char *str);
int		ft_putchar(const char c);
int		ft_putptr(void *ptr);
int		ft_putnbr_unsigned(unsigned int n);
int		ft_puthexa(unsigned long n, char caps);
size_t	ft_strlen(const char *s);

#endif
