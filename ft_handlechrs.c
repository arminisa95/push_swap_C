/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_handlechrs.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/28 13:59:23 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/07 15:07:51 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

static void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}

int	ft_handlechr(va_list *args, int *count, int fd)
{
	ft_putchar_fd((char)va_arg(*args, int), fd);
	(*count)++;
	return (1);
}

int	ft_handlestr(va_list *args, int *count, int fd)
{
	char	*temp;

	temp = va_arg(*args, char *);
	if (temp == NULL)
		temp = "(null)";
	while (*temp)
	{
		ft_putchar_fd(*temp, fd);
		temp++;
		(*count)++;
	}
	return (1);
}

int	ft_handlepercent(va_list *args, int *count, int fd)
{
	(void)args;
	write(fd, "%", 1);
	(*count)++;
	return (1);
}
