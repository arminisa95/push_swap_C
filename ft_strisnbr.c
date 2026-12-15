/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strisnbr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 15:29:07 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/15 15:43:21 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

static int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

bool	ft_strisnbr(const char *s)
{
	bool	itis;

	itis = false;
	if (ft_isdigit(*s) || (*s == '-' && ft_isdigit(*(s + 1))))
		itis = true;
	return (itis);
}
