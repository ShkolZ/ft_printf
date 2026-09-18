/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_funcs.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vbertych <vbertych@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/17 18:49:51 by vbertych          #+#    #+#             */
/*   Updated: 2026/09/18 04:05:13 by vbertych         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <stdint.h>
#include <unistd.h>

int	ft_putnbr_base(long nbr, char *base)
{
	int		base_len;
	int		written;

	written = 0;
	if (check_valid(base) == 0)
		return 0;
	base_len = ft_strlen(base);
	ft_putnbr(nbr, base_len, base, &written);
	return (written);
}

int	ft_putnbr_base_u(unsigned long nbr, char *base)
{
	int		base_len;
	int		written;

	written = 0;
	if (check_valid(base) == 0)
		return (0);
	base_len = ft_strlen(base);
	ft_putnbr_u(nbr, base_len, base, &written);
	return (written);
}

int	ft_putchar(int c)
{
	write(1, &c, 1);
	return (1);
}

int	ft_putstr(const char *s)
{
	size_t	i;

	if (!s)
	{
		ft_putstr("(null)");
		return (6);
	}
	i = 0;
	while (s[i])
	{
		write(1, &s[i], 1);
		i++;
	}
	return (i);
}

int	ft_puthex(unsigned long n, int format)
{
	if (format == UPPER)
	{
		return (ft_putnbr_base_u(n, "0123456789ABCDEF"));
	}
	else if (format == LOWER)
	{
		return (ft_putnbr_base_u(n, "0123456789abcdef"));
	}
	return 0;
}

int	ft_putptr(void *p)
{
	uintptr_t	adress;
	int			written;

	if (!p)
		return (ft_putstr("(nil)"));
	adress = (uintptr_t)p;
	ft_putstr("0x");
	written = ft_puthex(adress, LOWER);
	return (written + 2);
}
