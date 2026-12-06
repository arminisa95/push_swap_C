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
#include <limits.h>

typedef struct s_ranked
{
	int		value;
	t_list	*node;
}	t_ranked;

static int	ft_rank_cmp(t_ranked *left, t_ranked *right)
{
	if (left->value < right->value)
		return (-1);
	if (left->value > right->value)
		return (1);
	return (0);
}

static void	ft_rank_swap(t_ranked *a, t_ranked *b)
{
	t_ranked	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

static void	ft_rank_sift(t_ranked *items, size_t root, size_t end)
{
	size_t	child;

	if (end == 0)
		return ;
	while (root <= (end - 1) / 2)
	{
		child = root * 2 + 1;
		if (child < end && ft_rank_cmp(&items[child],
				&items[child + 1]) < 0)
			child++;
		if (ft_rank_cmp(&items[root], &items[child]) >= 0)
			return ;
		ft_rank_swap(&items[root], &items[child]);
		root = child;
	}
}

static void	ft_rank_sort(t_ranked *items, size_t n)
{
	size_t	i;
	size_t	end;

	i = n / 2;
	while (i > 0)
	{
		i--;
		ft_rank_sift(items, i, n - 1);
	}
	end = n;
	while (end > 1)
	{
		ft_rank_swap(&items[0], &items[end - 1]);
		end--;
		ft_rank_sift(items, 0, end - 1);
	}
}

t_range	ft_lstrange(t_list **a, size_t n)
{
	int		max;
	int		min;
	t_range	range;

	max = *(int *)(*a)->content;
	min = *(int *)(*a)->content;
	while (n--)
	{
		if (*(int *)(*a)->content > max)
			max = *(int *)(*a)->content;
		if (*(int *)(*a)->content < min)
			min = *(int *)(*a)->content;
		ft_rotate(a);
	}
	range.max = max;
	range.min = min;
	return (range);
}

void	ft_ranklist(t_list **a, int x, size_t n)
{
	t_range	range;
	double	r;
	int		diff;

	range = ft_lstrange(a, n);
	diff = range.max - range.min;
	while (n-- > 0)
	{
		r = (size_t)(*(int *)(*a)->content - range.min) * (x + 1) / (diff + 1);
		if ((int)r > x)
			r = x;
		(*a)->range = (int)r;
		ft_rotate(a);
	}
}

int	ft_rank_comp(t_list *a)
{
	t_list		*p;
	t_ranked	*items;
	size_t		n;
	size_t		i;
	size_t		rank;

	n = 0;
	p = a;
	while (p)
	{
		n++;
		p = p->next;
	}
	if (!n)
		return (1);
	if (n > INT_MAX || n > (size_t)-1 / sizeof(*items))
		return (0);
	items = malloc(n * sizeof(*items));
	if (!items && n)
		return (0);
	p = a;
	i = 0;
	while (p)
	{
		items[i].value = *(int *)p->content;
		items[i].node = p;
		p = p->next;
		i++;
	}
	ft_rank_sort(items, n);
	i = 0;
	rank = 0;
	while (i < n)
	{
		if (i && items[i].value != items[i - 1].value)
			rank = i;
		items[i].node->range = rank;
		i++;
	}
	free(items);
	return (1);
}

size_t	ft_bitsenbajts(size_t n)
{
	size_t	bits;
	size_t	max;

	if (n < 2)
		return (0);
	bits = 0;
	max = n - 1;
	while (max)
	{
		bits++;
		max >>= 1;
	}
	return (bits);
}

int	ft_totops(t_count *count)
{
	return (count->sa + count->sb + count->ss
		+ count->pa + count->pb
		+ count->ra + count->rb + count->rr
		+ count->rra + count->rrb + count->rrr);
}