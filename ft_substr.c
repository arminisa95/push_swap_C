/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 16:03:17 by mklegeri          #+#    #+#             */
/*   Updated: 2026/11/24 16:30:17 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*mem;
	size_t	strlen;

	strlen = ft_strlen(s);
	if (start >= strlen)
		len = 0;
	else if (len > strlen - start)
		len = strlen - start;
	mem = malloc(sizeof(char) * len + 1);
	if (!mem)
		return (NULL);
	if (start >= strlen)
	{
		*mem = '\0';
		return (mem);
	}
	s += start;
	strlen = len;
	while (len-- > 0)
		*mem++ = *s++;
	*mem = '\0';
	return (mem - strlen);
}
