/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 11:53:23 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/02 16:37:31 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"
#include <stdbool.h>
#include <unistd.h>

double	ft_compute_disorder(t_list **a)
{
	double	mistakes;
	double	total_pairs;
	t_list	*p;
	t_list	*q;

	total_pairs = 0;
	mistakes = 0;
	p = *a;
	while (p)
	{
		q = p->next;
		while (q)
		{
			total_pairs++;
			if (*(int *)p->content > *(int *)q->content)
				mistakes++;
			q = q->next;
		}
		p = p->next;
	}
	if (total_pairs == 0)
		return (0);
	return (mistakes / total_pairs);
}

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

void	ft_pushswap(t_list **list, char *select)
{
	size_t	n;
	double	disorder;
	bool	bench;
	int		success;
	t_count	count;

	bench = true;
	success = 1;
	count = (t_count){0};
	disorder = ft_compute_disorder(list);
	n = ft_lstsize(*list);
	if (ft_strncmp(select, "--simple", 9) == 0)
		ft_simp(list, n, &count);
	else if (ft_strncmp(select, "--medium", 9) == 0)
		ft_medi(list, n, &count);
	else if (ft_strncmp(select, "--complex", 10) == 0)
		success = ft_compl(list, n, &count);
	else if (ft_strncmp(select, "--adaptive", 11) == 0)
		success = ft_adaptive(list, n, disorder, &count);
	else
		return ;
	if (!success)
	{
		fprintf(stderr, "push_swap: failed to allocate rank data\n");
		return ;
	}
	if(bench)
	{
		benchmark(disorder, count, select);
	}
}
