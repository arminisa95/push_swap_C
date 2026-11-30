/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ranklist.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 17:30:49 by mklegeri          #+#    #+#             */
/*   Updated: 2026/11/27 11:56:53 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

static t_range ft_lstrange(t_list **a, size_t n)
{
	int	max;
	int	min;
	t_list	*p;
	t_range	range;

	max = *(int *)(*a)->content;
	min = *(int *)(*a)->content;
	while(n--)
	{
		p = (*a)->next;
		if (*(int*)p->content > max)
				max = *(int *)p->content;
		if (*(int*)p->content < min)
				min = *(int *)p->content;
		ft_rotate(a);
	}
	range.max = max; 
	range.min = min;
	return (range);
}

void	ft_ranklist(t_list **a, size_t x, size_t n)
{
	t_range	range;
	size_t	diff;

	range = ft_lstrange(a, n);
	diff = (size_t)((range.max - range.min) / x);
	while (n-- > 0)
	{
		(*a)->range = *(int *)(*a)->content / diff;
		ft_rotate(a);
	}
}
