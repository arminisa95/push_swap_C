/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ps_strat.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arimamov <arimamov@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 20:52:07 by arimamov          #+#    #+#             */
/*   Updated: 2026/12/02 20:53:07 by arimamov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

void	ft_simp(t_list **a, size_t n, t_count *count)
{
	t_list	*p;
	size_t	i;
	bool	sorted;

	if (n < 2)
		return ;
	sorted = false;
	while(!sorted)
	{
		sorted = true;
		i = 0;
		while (++i < n)
		{
			p = (*a)->next;
			if (*(int*)p->content < *(int *)(*a)->content)
			{
				count->sa += ft_swap(a);
				sorted = false;
			}
			count->ra += ft_rotate(a);
		}
		count->ra += ft_rotate(a);
	}
}

void	ft_medi(t_list **a, size_t n, t_count *count)
{
	int		x;
	size_t	j;
	size_t	lstsize;
	t_list	*b;

	if (n < 2)
		return ;
	b = NULL;
	x = ft_sqrt(n);
	ft_ranklist(a, x, n);
	while (x >= 0)
	{
		j = 0;
		while (j++ <= n)
		{
			while ((*a)->range == x)
				count->pa += ft_push(a, &b);
			count->ra += ft_rotate(a);
		}
		ft_lstalign(a, count, ft_sqrt(n), x);
		/*		while (j != x && (*a)->range > x && x != 0)
			count->ra += ft_rotate(a);
		if (j != x)
			count->rra += ft_rrotate(a, ft_lstsize(*a));
		while (j != x && (*a)->range != x + 1)
			count->ra += ft_rotate(a);
		*/
		lstsize = ft_lstsize(b);
		ft_simp(&b, lstsize, count);
		ft_refillb(a, &b, lstsize, count);
		x--;
	}
}

int	ft_compl(t_list **a, size_t n, t_count *count)
{
	size_t	bit;
	size_t	i;
	size_t	bits_max;
	t_list	*b;

	if (n < 2)
		return (1);
	b = NULL;
	if (!ft_rank_comp(*a))
		return (0);
	bits_max = ft_bitsenbajts(n);
	bit = 0;
	while (bit < bits_max)
	{
		i = 0;
		while (i < n)
		{
			if (((*a)->range >> bit) & 1)
				count->ra += ft_rotate(a);
			else
				count->pb += ft_push(a, &b);
			i++;
		}
		while (b)
			count->pa += ft_push(&b, a);
		bit++;
	}
	return (1);
}

int	ft_adaptive(t_list **a, size_t n, double disorder, t_count *count)
{
	if (disorder < 0.2)
		ft_simp(a, n, count);
	else if (disorder < 0.5)
		ft_medi(a, n, count);
	else
		return (ft_compl(a, n, count));
	return (1);
}

void	benchmark(double disorder, t_count count, char *select)
{
	fprintf(stderr, "[bench] disorder: %.2f%%\n", disorder * 100);
	if (ft_strncmp(select, "--simple", 9) == 0)
		fprintf(stderr, "[bench] strategy: Simple / O(n^2)\n");
	else if (ft_strncmp(select, "--medium", 9) == 0)
		fprintf(stderr, "[bench] strategy: Medium / O(n sqrt(n))\n");
	else if (ft_strncmp(select, "--complex", 10) == 0)
		fprintf(stderr, "[bench] strategy: Complex / O(n log n) ops\n");
	else if (ft_strncmp(select, "--adaptive", 11) == 0)
	{
		if (disorder < 0.2)
			fprintf(stderr, "[bench] strategy: Adaptive / Simple / O(n^2) ops\n");
		else if (disorder < 0.5)
			fprintf(stderr, "[bench] strategy: Adaptive / Medium / O(n sqrt(n)) ops\n");
		else
			fprintf(stderr, "[bench] strategy: Adaptive / Complex / O(n log n) ops\n");
	}
	fprintf(stderr, "[bench] total_ops: %d\n", ft_totops(&count));
	fprintf(stderr, "[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n",
		count.sa, count.sb, count.ss, count.pa, count.pb);
	fprintf(stderr, "[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n",
		count.ra, count.rb, count.rr, count.rra, count.rrb, count.rrr);
}
