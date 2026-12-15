/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_compl.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:32:48 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/14 12:28:05 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

static size_t	ft_bitlength(unsigned int value)
{
	size_t	bits;

	bits = 0;
	while (value)
	{
		value >>= 1;
		bits++;
	}
	return (bits);
}

static size_t	ft_bitwidth(t_list **a, size_t n)
{
	size_t	width;
	size_t	bits;
	int		value;

	width = 1;
	while (n--)
	{
		value = *(int *)(*a)->content;
		if (value < 0)
			bits = ft_bitlength((unsigned int)(-(value + 1))) + 1;
		else
			bits = ft_bitlength((unsigned int)value) + 1;
		if (bits > width)
			width = bits;
		a = &(*a)->next;
	}
	return (width);
}

static void	ft_bitcheck(t_list **a, t_list **b, size_t bit,
		size_t sign_bit, t_count *count)
{
	int	value;

	value = *(int *)(*a)->content;
	if ((bit < sign_bit && (((unsigned int)value >> bit) & 1))
		|| (bit == sign_bit && value >= 0))
	{
		count->ra += ft_rotate(a);
		ft_putstdout("ra\n", 3, count->bench);
	}
	else
	{
		count->pb += ft_push(a, b);
		ft_putstdout("pb\n", 3, count->bench);
	}
}

void	ft_compl(t_list **a, size_t n, t_count *count)
{
	t_list	*b;
	size_t	bit;
	size_t	i;
	size_t	width;

	bit = 0;
	b = NULL;
	if (n == 0)
		return ;
	width = ft_bitwidth(a, n);
	while (bit < width)
	{
		i = 0;
		while (i++ < n)
		{
			ft_bitcheck(a, &b, bit, width - 1, count);
		}
		while (b)
		{
			count->pa += ft_push(&b, a);
			ft_putstdout("pa\n", 3, count->bench);
		}
		bit++;
	}
}
