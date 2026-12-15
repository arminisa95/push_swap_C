/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_stackoperations.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 15:47:13 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/04 15:55:04 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

int	ft_swap(t_list **a)
{
	t_list	*p;
	void	*t;

	if (!*a || !(*a)->next)
		return (0);
	p = (*a)->next;
	t = (*a)->content;
	(*a)->content = p->content;
	p->content = t;
	return (1);
}

int	ft_push(t_list **a, t_list **b)
{
	t_list	*p;

	if (!*a)
		return (0);
	p = *a;
	(*a) = (*a)->next;
	ft_lstadd_front(b, p);
	return (1);
}

int	ft_rotate(t_list **a)
{
	t_list	*head;
	t_list	*tail;

	if (!*a || !(*a)->next)
		return (0);
	head = *a;
	*a = head->next;
	head->next = NULL;
	tail = ft_lstlast(*a);
	tail->next = head;
	return (1);
}

int	ft_rrotate(t_list **a, size_t n)
{
	t_list	*p;

	if (*a == NULL || (*a)->next == NULL)
		return (0);
	p = ft_lstlast(*a);
	p->next = *a;
	*a = p;
	while (n-- > 1)
		p = p->next;
	p->next = NULL;
	return (1);
}
