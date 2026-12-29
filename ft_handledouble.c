/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_handlefloat.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 13:49:30 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/15 14:52:03 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

int	ft_handledouble(va_list *args, int *count, int fd)
{
	double	temp;
	int		scaled;

	temp = va_arg(*args, double);
	scaled = (int)(temp * 10000.0f);
	ft_putnbr_fd(scaled / 100, fd);
	count += ft_countdigits(scaled);
	write(fd, ".", 1);
	count++;
	scaled = scaled % 100;
	if (scaled > 9)
		ft_putnbr_fd(scaled, fd);
	else if (scaled > 0 && scaled < 10)
	{
		write(fd, "0", 1);
		ft_putnbr_fd(scaled, fd);
	}
	else
		write(fd, "00", 2);
	count += 2;
	return (1);
}
