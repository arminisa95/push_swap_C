/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 11:53:23 by mklegeri          #+#    #+#             */
/*   Updated: 2026/11/27 16:48:32 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"
#include <stdbool.h>
#include <unistd.h>

void	ft_swap(t_list **a)
{
	t_list	*p;
	void	*t;

	if (!*a || !(*a)->next)
		return ;
	p = (*a)->next;
	t = (*a)->content;
	(*a)->content = p->content;
	p->content = t;
}

void	ft_push(t_list **a, t_list **b)
{
	t_list	*p;

	if (!*a)
		return ;
	p = *a;
	(*a) = (*a)->next;
	ft_lstadd_front(b, p);

}

void	ft_rotate(t_list **a)
{
	t_list	*head;
	t_list	*tail;

	if (!*a || !(*a)->next)
		return ;
	head = *a;
	*a = head->next;
	head->next = NULL;
	tail = ft_lstlast(*a);
	tail->next = head;
}

void	ft_rrotate(t_list **a, size_t n)
{
	t_list	*p;

	p = ft_lstlast(*a);
	p->next = *a;
	*a = p;
	while (n-- > 0)
		p = p->next;
	p->next = NULL;
}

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
			if (p->content > q->content)
				mistakes++;
			q = q->next;
		}
		p = p->next;
	}
	return (mistakes / total_pairs);
}

static void ft_simp(t_list **a, size_t n)
{
    size_t  i;
    size_t  j;
    bool    sorted;

    if (!*a || n < 2)
        return ;
    i = 0;
    sorted = false;
    while (!sorted)
    {
        sorted = true;
        j = 0;
        while (j < n - i - 1)
        {
            if (*(int *)(*a)->content > *(int *)(*a)->next->content)
            {
                ft_swap(a);
                sorted = false;
            }
            ft_rotate(a);
            j++;
        }
        ft_rotate(a);
        i++;
    }
}

static size_t	ft_sqrt(size_t	n)
{
	size_t	y;

	y = 1;
	while ((y * y) < n)
		y++;
	return (y);
}

static int	**ft_medi(t_list **a, t_list **b, size_t n)
{
	size_t	x;
	size_t	j;
	size_t	lstsize;
	int	range;
	
	x = ft_sqrt(n);
	ft_ranklist(a, x, n);
	while (x > 0)
	{
		j = 0;
		while (j++ < n)
		{
			if ((*a)->range == x)
					ft_push(a, b);
			ft_rotate(a);
		}
		ft_rotate(a);
		lstsize = ft_lstsize(*b);
		ft_simp(b, lstsize);
		while (*b)
		{
			ft_push(b, a);
			lstsize--;
			if (lstsize > 1 && *b)
				ft_rrotate(b, n);
		}
		x--;
	}
}
/*
static int	*ft_compl(int *list)
{
	(void)list;
	
	return (NULL);
}
*/
void	ft_pushswap(t_list **list, t_list **listb, char *select)
{
	size_t	n;
	(void) select;

	n = ft_lstsize(*list);
	if (ft_strncmp(select, "--simple", 8) == 0)
		ft_simp(list, n);
	else if (ft_strncmp(select, "--medium", 8) == 0)
		ft_medi(list, listb, n);
//	else if (ft_strncmp(select, "--complex", 9) == 0)
//		ft_compl(list, listb, n);
	else
		return ;
}
