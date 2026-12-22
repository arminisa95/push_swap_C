/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ranklist.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 17:30:49 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/16 17:15:37 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

static t_range ft_lstrange(t_list **a, size_t n, t_count *count)
{
	int	max;
	int	min;
	t_range	range;

	max = *(int *)(*a)->content;
	min = *(int *)(*a)->content;
	while(n--)
	{
		if (*(int *)(*a)->content > max)
				max = *(int *)(*a)->content;
		if (*(int *)(*a)->content < min)
				min = *(int *)(*a)->content;
		count->ra += ft_rotate(a);
		ft_putstdout("ra\n", 3, count->bench);
	}
	range.max = max; 
	range.min = min;
	return (range);
}

void	ft_ranklist(t_list **a, int x, size_t n, t_count *count)
{
	t_range	range;
	double	r;

	range = ft_lstrange(a, n, count);
	while (n-- > 0)
	{
		r = (size_t)((*(int *)(*a)->content - range.min) * (x + 1) / (range.max - range.min + 1));
		if ((int)r > x)
			r = x;
		(*a)->range = (int)r;
		count->pa += ft_rotate(a);
		ft_putstdout("ra\n", 3, count->bench);
	}
}
