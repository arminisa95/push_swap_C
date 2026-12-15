/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_handlenbrs.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 13:23:21 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/14 14:21:15 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

void	ft_putnbr_fd(int n, int fd)
{
	if (n < 0)
	{
		if (n == -2147483648)
		{
			write(fd, "-2147483648", 11);
			return ;
		}
		else
			write(fd, "-", 1);
		n = -n;
	}
	if (n > 9)
	{
		ft_putnbr_fd(n / 10, fd);
	}
	n = n % 10 + '0';
	write(fd, &n, 1);
}

size_t	ft_countdigits(long n)
{
	size_t	len;

	len = 1;
	if (n < 0)
	{
		len++;
		n = -n;
	}
	while (n > 9)
	{
		n /= 10;
		len++;
	}
	return (len);
}

int	ft_handledig(va_list *args, int *count, int fd)
{
	int	temp;

	temp = va_arg(*args, int);
	ft_putnbr_fd(temp, fd);
	*count += ft_countdigits((long)temp);
	return (1);
}

static int	ft_putunsignednbr(unsigned int n, int fd)
{
	if (n > 9)
		ft_putunsignednbr(n / 10, fd);
	n = n % 10;
	ft_putnbr_fd(n, fd);
	return (1);
}

int	ft_handleuint(va_list *args, int *count, int fd)
{
	unsigned int	temp;

	temp = va_arg(*args, unsigned int);
	ft_putunsignednbr(temp, fd);
	*count += ft_countdigits((long)temp);
	return (1);
}
