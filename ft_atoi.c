/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: arimamov <arimamov@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/14 13:20:16 by arimamov          #+#    #+#             */
/*   Updated: 2026/10/27 15:01:41 by arimamov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"
#include <limits.h>

int	ft_atoi(const char *nptr)
{
	long	result;
	int		sign;
	int		i;

	result = 0;
	sign = 1;
	i = 0;
	while ((nptr[i] >= 9 && nptr[i] <= 13) || nptr[i] == ' ')
		i++;
	if (nptr[i] == '-' || nptr[i] == '+')
	{
		if (nptr[i] == '-')
			sign = -1;
		i++;
	}
	while (nptr[i] >= '0' && nptr[i] <= '9')
	{
		result = result * 10 + (nptr[i] - '0');
		if (sign == 1 && result > INT_MAX)
			return (INT_MAX);
		if (sign == -1 && result > (long)INT_MAX + 1)
			return (INT_MIN);
		i++;
	}
	return ((int)(result * sign));
}

bool	ft_intinrange(const char *s)
{
	const char	*p;
	const char	*limit;
	size_t		len;

	p = s;
	if (*p == '-' || *p == '+')
		p++;
	len = ft_strlen(p);
	if (len > 10)
		return (false);
	if (len == 10)
	{
		limit = "2147483647";
		if (s[0] == '-')
			limit = "2147483648";
		if (ft_strncmp(p, limit, 10) > 0)
			return (false);
	}
	return (true);
}
