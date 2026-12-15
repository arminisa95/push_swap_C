/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_medi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:48:22 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/15 16:52:25 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

static size_t	ft_sqrt(size_t	n)
{
	size_t	y;

	y = 1;
	while ((y * y) < n)
	{
		y++;
		if ((y * y) > n)
		{
			y--;
			break ;
		}
	}
	return (y);
}

static void	ft_refill(t_list **a, t_list **b, size_t lstsize, t_count *count)
{
	while (lstsize)
	{
		if (lstsize > 1)
		{
			count->rrb += ft_rrotate(b, lstsize);
			ft_putstdout("rrb\n", 4, count->bench);
		}
		count->pb += ft_push(b, a);
		ft_putstdout("pb\n", 3, count->bench);
		lstsize--;
	}
}

static void	ft_lstalign(t_list **a, t_count *count, size_t n, int x)
{
	int		i;
	size_t	lstsize;

	lstsize = ft_lstsize(*a);
	while (ft_sqrt(n) != x && (*a)->range > x && x != 0)
	{
		count->ra += ft_rotate(a);
		ft_putstdout("ra\n", 3, count->bench);
	}
	i = n - lstsize;
	while (x == 0 && i-- > 0)
	{
		count->rra += ft_rrotate(a, lstsize);
		ft_putstdout("rra\n", 4, count->bench);
	}
	while (x != 0 && ft_sqrt(n) != x && (*a)->range != x + 1 && lstsize--)
	{
		count->ra += ft_rotate(a);
		ft_putstdout("ra\n", 3, count->bench);
	}
}

static t_list	*ft_pushrange(t_list **a, size_t n, t_count *count, int x)
{
	t_list	*b;
	size_t	j;

	j = 0;
	b = NULL;
	while (j++ < n)
	{
		while ((*a)->range == x)
		{
			count->pa += ft_push(a, &b);
			ft_putstdout("pa\n", 3, count->bench);
		}
		count->ra += ft_rotate(a);
		ft_putstdout("ra\n", 3, count->bench);
	}
	return (b);
}

void	ft_medi(t_list **a, size_t n, t_count *count)
{
	t_list	*b;
	int		x;
	size_t	lstsize;
	int		range;

	x = ft_sqrt(n);
	ft_ranklist(a, x, n, count);
	b = NULL;
	while (x >= 0)
	{
		b = ft_pushrange(a, n, count, x);
		if (b)
		{
			lstsize = ft_lstsize(b);
			ft_lstalign(a, count, n, x);
			ft_simp(&b, lstsize, count);
			ft_refill(a, &b, lstsize, count);
		}
		x--;
	}
}
