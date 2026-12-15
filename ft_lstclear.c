/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstclear.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 16:58:49 by mklegeri          #+#    #+#             */
/*   Updated: 2026/11/24 14:37:52 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"
#include <stdlib.h>

void	ft_lstclear(t_list **lst, void (*del)(void *))
{
	t_list	*victim;
	t_list	*next;

	if (!*lst)
		return ;
	victim = *lst;
	while (victim)
	{
		next = victim->next;
		ft_lstdelone(victim, del);
		victim = next;
	}
	*lst = NULL;
}
