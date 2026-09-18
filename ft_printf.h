/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vbertych <vbertych@student.42prague.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/11 21:51:56 by vbertych          #+#    #+#             */
/*   Updated: 2026/09/18 00:18:01 by vbertych         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stddef.h>
# define UPPER 1
# define LOWER 0

int		ft_putnbr_base(long nbr, char *base);
int		ft_putnbr_base_u(unsigned long nbr, char *base);
int		ft_printf(const char *format, ...);
int		ft_putchar(int c);
int		ft_putstr(const char *s);
int		ft_puthex(unsigned long n, int format);
int		ft_putptr(void *p);
void	ft_putnbr(long nb, int base, char *base_str, int *written);
void	ft_putnbr_u(unsigned long nb, int base, char *base_str, int *written);
int		check_valid(char *str);
int		ft_strlen(char *str);



#endif

