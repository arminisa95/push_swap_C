/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_handlehex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 11:10:11 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/07 15:09:02 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

static char	ft_hexdigit(unsigned long nbr, bool up)
{
	if (nbr < 10)
		return ('0' + nbr);
	if (up)
		return ('A' + (nbr - 10));
	return ('a' + (nbr - 10));
}

static void	ft_writehex(unsigned long long nbr, bool up, int *count, int fd)
{
	char	c;

	if (nbr >= 16)
		ft_writehex(nbr / 16, up, count, fd);
	c = ft_hexdigit(nbr % 16, up);
	write(fd, &c, 1);
	(*count)++;
}

int	ft_handleptr(va_list *args, int *count, int fd)
{
	unsigned long long	temp;

	temp = va_arg(*args, unsigned long long);
	if (!temp)
	{
		write(fd, "(nil)", 5);
		*count += 5;
		return (1);
	}
	write(fd, "0x", 2);
	*count += 2;
	ft_writehex(temp, false, count, fd);
	return (1);
}

int	ft_handlehexup(va_list *args, int *count, int fd)
{
	unsigned int	temp;

	temp = va_arg(*args, unsigned int);
	ft_writehex(temp, true, count, fd);
	return (1);
}

int	ft_handlehexlow(va_list *args, int *count, int fd)
{
	unsigned int	temp;

	temp = va_arg(*args, unsigned int);
	ft_writehex(temp, false, count, fd);
	return (1);
}
