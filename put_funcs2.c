/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   put_funcs2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vbertych <vbertych@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/18 04:10:14 by vbertych          #+#    #+#             */
/*   Updated: 2026/09/18 04:11:21 by vbertych         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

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
