/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_compl.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:32:48 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/17 17:46:39 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

static size_t	ft_bitlength(unsigned int value)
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
	size_t	temp;

	i = 0;
	j = 0;
	while (i < n)
	{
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

static void	ft_radixrank(t_list **a, size_t n, size_t rank)
{
	t_list	*lst;
	int	*value;
	int	*p;

	value = malloc(sizeof(int) * n);
	p = value;
	lst = *a;
	while (lst)
	{
		*p++ = *(int *)lst->content;
		lst = lst->next;
	}
	ft_sortarray(value, n);
	lst = *a;
	while (rank < n)
	{
		while (lst)
		{
			if (*(int *)lst->content == value[rank])
				lst->range = rank;
		lst = lst->next;
		}
		rank++;
	}
	free(value);
}

static void	ft_bitcheck(t_list **a, t_list **b, size_t bit, t_count *count)
{
	if (((unsigned int)*(int *)(*a)->content >> bit) & 1)
	{
		count->ra += ft_rotate(a);
		ft_putstdout("ra\n", 3, count->bench);
	}
	else
	{
		count->pb += ft_push(a, b);
		ft_putstdout("pb\n", 3, count->bench);
	}
}

void	ft_compl(t_list **a, size_t n, t_count *count)
{
	t_list	*b;
	size_t	bit;
	size_t	i;
	size_t	bitmax;

	bit = 0;
	b = NULL;
	bitmax = ft_bitlength(n);
	ft_radixrank(a, n, 0);
	while (bit < bitmax)
	{
		i = 0;
		while (i++ < n)
			ft_bitcheck(a, &b, bit, count);
		while (b)
		{
			count->pa += ft_push(&b, a);
			ft_putstdout("pa\n", 3, count->bench);
		}
		bit++;
	}
}
