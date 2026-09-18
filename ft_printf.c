/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vbertych <vbertych@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 21:53:38 by vbertych          #+#    #+#             */
/*   Updated: 2026/09/17 20:30:37 by vbertych         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	choose_operation(char c, va_list args)
{
	if (c == 'd')
		return (ft_putnbr_base(va_arg(args, int), "0123456789"));
	else if (c == 's')
		return (ft_putstr(va_arg(args, char *)));
	else if (c == 'c')
		return (ft_putchar(va_arg(args, int)));
	else if (c == 'i')
		return (ft_putnbr_base(va_arg(args, int), "0123456789"));
	else if (c == 'p')
		return (ft_putptr(va_arg(args, void *)));
	else if (c == 'x')
		return (ft_puthex(va_arg(args, unsigned int), LOWER));
	else if (c == 'X')
		return (ft_puthex(va_arg(args, unsigned int), UPPER));
	else if (c == '%')
		return (ft_putchar('%'));
	else if (c == 'u')
		return (ft_putnbr_base_u(va_arg(args, unsigned int), "0123456789"));
	else
	{
		ft_putchar('%');
		ft_putchar(c);
		return (2);
	}
}

int	ft_printf(const char *format, ...)
{
	va_list		args;
	size_t		i;
	int			written;

	written = 0;
	format = format;
	va_start(args, format);
	i = 0;
	while (format[i])
	{
		if (format[i] == '%')
		{
			i++;
			written += choose_operation(format[i], args);
		}
		else
			written += ft_putchar(format[i]);
		i++;
	}
	va_end(args);
	return (written);
}

