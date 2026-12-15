/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 11:53:23 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/14 16:11:08 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

void	ft_adaptive(t_list **a, size_t n, double disorder, t_count *count)
{
	if (disorder < 0.2)
	{
		count->strat = "Adaptive / O(n2)";
		ft_simp(a, n, count);
	}
	else if (disorder < 0.5)
	{
		count->strat = "Adaptive / O(n√n)";
		ft_medi(a, n, count);
	}
	else
	{
		count->strat = "Adaptive / O(n log n)";
		ft_compl(a, n, count);
	}
}

void	ft_benchmark(double disorder, t_count *count)
{
	ft_printf(2, "[bench] disorder: %f%%\n", disorder);
	ft_printf(2, "[bench] strategy: %s\n", count->strat);
	ft_printf(2, "[bench] total_ops: %d\n", count->sa + count->sb + count->ss +
		count->pa + count->pb + count->ra + count->rb +
		count->rr + count->rra + count->rrb + count->rrr);
	ft_printf(2, "[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n",
		count->sa, count->sb, count->ss, count->pa, count->pb);
	ft_printf(2, "[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n",
		count->ra, count->rb, count->rr, count->rra, count->rrb, count->rrr);

}

static double	ft_roundtotwodec(double value)
{
	int	nbr;

	if (value >= 0.0)
		nbr = (int)(value * 100 + 0.5);
	else
		nbr = (int)(value * 100 - 0.5);
	return (nbr / 100.0);
}

double	ft_compute_disorder(t_list **a)
{
	double	mistakes;
	double	total_pairs;
	t_list	*p;
	t_list	*q;

	total_pairs = 0;
	mistakes = 0;
	p = *a;
	while (p)
	{
		q = p->next;
		while (q)
		{
			total_pairs++;
			if (*(int *)p->content > *(int *)q->content)
				mistakes++;
			q = q->next;
		}
		p = p->next;
	}
	return (ft_roundtotwodec(mistakes / total_pairs));
}

void	ft_pushswap(t_list **list, t_count *count, char select)
{
	size_t	n;
	double	disorder;

	n = ft_lstsize(*list);
	if (n < 2)
		return ;
	disorder = ft_compute_disorder(list);
	if (select == 'S')
		ft_simp(list, n, count);
	else if (select == 'M')
		ft_medi(list, n, count);
	else if (select == 'C')
		ft_compl(list, n, count);
	else		
		ft_adaptive(list, n, disorder, count);
	if (count->bench)
		ft_benchmark(disorder, count);
	return ;
}
