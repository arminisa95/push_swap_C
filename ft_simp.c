/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_simp.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:50:18 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/14 12:24:32 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

void	ft_simp(t_list **a, size_t n, t_count *count)
{
	size_t	i;
	bool	sorted;

	if (n < 2)
		return ;
	sorted = false;
	while (!sorted)
	{
		sorted = true;
		i = 0;
		while (++i < n)
		{
			if (*(int *)(*a)->next->content < *(int *)(*a)->content)
			{
				count->sa += ft_swap(a);
				ft_putstdout("sa\n", 3, count->bench);
				sorted = false;
			}
			count->ra += ft_rotate(a);
			ft_putstdout("ra\n", 3, count->bench);
		}
		count->ra += ft_rotate(a);
		ft_putstdout("ra\n", 3, count->bench);
	}
}
