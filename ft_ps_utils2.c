/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ranklist.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 17:30:49 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/02 15:05:38 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

void	ft_bench(double disorder, t_count *count,
		char *strategy)
{
	
}

void	ft_refillb(t_list **a, t_list **b, size_t lstsize, t_count *count)
{
	while (lstsize)
	{
		if (lstsize > 1)
			count->rrb += ft_rrotate(b, lstsize);
		count->pb += ft_push(b, a);
		lstsize--;
	}
}

void	ft_lstalign(t_list **a, t_count *count, size_t j, int x)
{
	while (j != x && (*a)->range > x && x != 0)
		count->ra += ft_rotate(a);
	if (j != x)
		count->rra += ft_rrotate(a, ft_lstsize(*a));
	while (j != x && (*a)->range != x + 1)
		count->ra += ft_rotate(a);
}