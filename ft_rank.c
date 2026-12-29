/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_rank.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:48:22 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/29 00:00:00 by arimamov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_pushswap.h"

size_t	ft_bitlength(unsigned int value)
{
	size_t	bits;

	bits = 0;
	while (value)
	{
		value >>= 1;
		bits++;
	}
	return (bits);
}

static void	ft_sortarray(int *value, size_t n)
{
	size_t	i;
	size_t	j;
	int		temp;

	i = 0;
	while (i < n)
	{
		j = i + 1;
		while (j < n)
		{
			if (value[i] > value[j])
			{
				temp = value[i];
				value[i] = value[j];
				value[j] = temp;
			}
			j++;
		}
		i++;
	}
}

static int	ft_rankof(const int *vals, int val, size_t n)
{
	size_t	lo;
	size_t	hi;
	size_t	mid;

	lo = 0;
	hi = n;
	while (lo < hi)
	{
		mid = (lo + hi) / 2;
		if (vals[mid] < val)
			lo = mid + 1;
		else
			hi = mid;
	}
	return ((int)lo);
}

void	ft_assign_ranks(t_list **a, size_t n)
{
	t_list	*lst;
	int		*vals;
	int		*p;

	vals = malloc(sizeof(int) * n);
	if (!vals)
		exit(1);
	p = vals;
	lst = *a;
	while (lst)
	{
		*p++ = *(int *)lst->content;
		lst = lst->next;
	}
	ft_sortarray(vals, n);
	lst = *a;
	while (lst)
	{
		lst->range = ft_rankof(vals, *(int *)lst->content, n);
		lst = lst->next;
	}
	free(vals);
}
