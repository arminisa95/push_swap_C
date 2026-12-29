/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_compl.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:32:48 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/29 00:00:00 by arimamov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

void	ft_compl(t_list **a, size_t n, t_count *count)
{
	t_list	*b;
	t_radix	r;

	if (n < 2)
		return ;
	b = NULL;
	r.main = a;
	r.scratch = &b;
	r.count = count;
	r.m = n;
	r.lo = 0;
	r.hi = ft_bitlength(n - 1);
	r.swapped = false;
	r.desc = false;
	ft_assign_ranks(a, n);
	ft_radixbits(&r);
}
