/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/13 17:46:35 by mklegeri          #+#    #+#             */
/*   Updated: 2026/11/24 14:38:46 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"
#include <stdlib.h>

static t_list	*ft_createnode(t_list *lst, t_list *head,
			void *(*f)(void *), void (*del)(void *))
{
	t_list	*node;

	node = ft_lstnew(f(lst->content));
	if (!node)
	{
		del(node);
		ft_lstclear(&head, del);
		return (NULL);
	}
	return (node);
}

t_list	*ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *))
{
	t_list	*head;
	t_list	*last;
	t_list	*node;

	head = NULL;
	last = NULL;
	while (lst)
	{
		node = ft_createnode(lst, head, f, del);
		if (!node)
			return (NULL);
		if (!head)
			head = node;
		else
			last->next = node;
		if (!lst->next)
			break ;
		lst = lst->next;
		last = node;
	}
	return (head);
}
