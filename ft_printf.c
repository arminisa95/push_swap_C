/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/26 13:23:52 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/15 14:49:34 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

static void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}

static t_handler	ft_spec(char c)
{
	size_t		i;
	char		*conv;
	t_handler	handler [10];

	handler[0] = ft_handlechr;
	handler[1] = ft_handlestr;
	handler[2] = ft_handleptr;
	handler[3] = ft_handledig;
	handler[4] = ft_handledig;
	handler[5] = ft_handleuint;
	handler[6] = ft_handlehexlow;
	handler[7] = ft_handlehexup;
	handler[8] = ft_handlepercent;
	handler[9] = ft_handledouble;
	conv = "cspdiuxX%f";
	i = 0;
	while (conv[i] && conv[i] != c)
		i++;
	if (!conv[i])
		return (NULL);
	return (handler[i]);
}

int	ft_printf(int fd, const char *input, ...)
{
	va_list		args;
	t_handler	handler;
	int			count;

	count = 0;
	va_start(args, input);
	while (*input)
	{
		if (*input == '%')
		{
			input++;
			handler = ft_spec(*input);
			if (handler)
				handler(&args, &count, fd);
		}
		else
		{
			ft_putchar_fd(*input, fd);
			count++;
		}
		input++;
	}
	va_end(args);
	return (count);
}
