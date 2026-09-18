/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vbertych <vbertych@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/17 18:47:34 by vbertych          #+#    #+#             */
/*   Updated: 2026/09/17 20:20:02 by vbertych         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "ft_printf.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

void	ft_putnbr(long nb, int base, char *base_str, int *written)
{
	char	rem;

	if (nb < 0)
	{
		write(1, "-", 1);
		*written = *written + 1;
		nb = -nb;
	}
	if (nb / base == 0)
	{
		rem = base_str[(nb % base)];
		write(1, &rem, 1);
		*written = *written + 1;
		return ;
	}
	rem = base_str[nb % base];
	ft_putnbr(nb / base, base, base_str, written);
	write(1, &rem, 1);
	*written = *written + 1;

}

void	ft_putnbr_u(unsigned long nb, int base, char *base_str, int *written)
{
	char	rem;

	rem = base_str[nb % base];
	if (nb / base != 0)
		ft_putnbr_u(nb / base, base, base_str, written);
	write(1, &rem, 1);
	*written = *written + 1;
}

int	check_valid(char *str)
{
	int	i;
	int	j;

	i = 0;
	if (ft_strlen(str) < 2)
		return (0);
	while (str[i] != '\0')
	{
		if (str[i] == '+' || str[i] == '-')
			return (0);
		j = i + 1;
		while (str[j] != '\0')
		{
			if (str[i] == str[j])
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

