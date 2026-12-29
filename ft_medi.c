/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_medi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:48:22 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/29 00:00:00 by arimamov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

static size_t	ft_groupsize(t_list *a, int high, size_t low)
{
	size_t	size;

	size = 0;
	while (a)
	{
		if ((a->range >> low) == high)
			size++;
		a = a->next;
	}
	return (size);
}

static void	ft_extract(t_list **a, t_list **b, size_t gsize,
		t_count *count)
{
	size_t	stacksz;
	size_t	i;

	stacksz = ft_lstsize(*a);
	i = gsize;
	while (i--)
	{
		count->rra += ft_rrotate(a, stacksz);
		ft_putstdout("rra\n", 4);
	}
	i = gsize;
	while (i--)
	{
		count->pb += ft_push(a, b);
		ft_putstdout("pb\n", 3);
	}
}

static size_t	ft_sortgroup(t_list **a, t_list **b, size_t low,
		t_count *count)
{
	size_t	gsize;
	size_t	i;
	int		high;
	t_radix	r;

	high = ft_lstlast(*a)->range >> low;
	gsize = ft_groupsize(*a, high, low);
	ft_extract(a, b, gsize, count);
	r.main = b;
	r.scratch = a;
	r.count = count;
	r.m = gsize;
	r.lo = 0;
	r.hi = low;
	r.swapped = true;
	r.desc = true;
	ft_radixbits(&r);
	i = gsize;
	while (i--)
	{
		count->pa += ft_push(b, a);
		ft_putstdout("pa\n", 3);
	}
	return (gsize);
}

void	ft_medi(t_list **a, size_t n, t_count *count)
{
	t_list	*b;
	size_t	low;
	size_t	rem;
	t_radix	r;

	if (n < 2)
		return ;
	b = NULL;
	low = ft_bitlength(n - 1) / 2;
	ft_assign_ranks(a, n);
	r.main = a;
	r.scratch = &b;
	r.count = count;
	r.m = n;
	r.lo = low;
	r.hi = ft_bitlength(n - 1);
	r.swapped = false;
	r.desc = false;
	ft_radixbits(&r);
	rem = n;
	while (rem > 0)
		rem -= ft_sortgroup(a, &b, low, count);
}
