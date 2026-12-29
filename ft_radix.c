/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_radix.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:48:22 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/29 00:00:00 by arimamov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_pushswap.h"

static void	ft_radixrotate(t_radix *r)
{
	if (!ft_rotate(r->main))
		return ;
	if (r->swapped)
	{
		r->count->rb++;
		ft_putstdout("rb\n", 3);
	}
	else
	{
		r->count->ra++;
		ft_putstdout("ra\n", 3);
	}
}

static void	ft_radixpush(t_radix *r, size_t *moved)
{
	if (!ft_push(r->main, r->scratch))
		return ;
	if (r->swapped)
	{
		r->count->pa++;
		ft_putstdout("pa\n", 3);
	}
	else
	{
		r->count->pb++;
		ft_putstdout("pb\n", 3);
	}
	(*moved)++;
}

static void	ft_radixpull(t_radix *r)
{
	if (r->swapped)
	{
		r->count->pb += ft_push(r->scratch, r->main);
		ft_putstdout("pb\n", 3);
	}
	else
	{
		r->count->pa += ft_push(r->scratch, r->main);
		ft_putstdout("pa\n", 3);
	}
}

void	ft_radixbits(t_radix *r)
{
	size_t	bit;
	size_t	i;
	size_t	moved;
	int		set;

	bit = r->lo;
	while (bit < r->hi)
	{
		moved = 0;
		i = 0;
		while (i++ < r->m)
		{
			set = ((unsigned int)(*r->main)->range >> bit) & 1;
			if (r->desc)
				set = !set;
			if (set)
				ft_radixrotate(r);
			else
				ft_radixpush(r, &moved);
		}
		i = moved;
		while (i--)
			ft_radixpull(r);
		bit++;
	}
}
