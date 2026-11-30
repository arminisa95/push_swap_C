/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 15:59:49 by mklegeri          #+#    #+#             */
/*   Updated: 2026/11/27 15:45:40 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"
#include <stdio.h>

static void	ft_printint(void *content)
{
	printf("| %d |", *(int *)content);
}

int	main(int argc, char **argv)
{
	int		i;
	char		**nbrs;
	int		*value;
	t_list	*list;
	t_list	*listb;
	t_list	*node;

	list = NULL;
	listb = NULL;
	nbrs = ft_split(argv[2], ' ');
	i = 0;
	while (nbrs[i])
	{
		value = malloc(sizeof *value);
		if (!value)
			break ;
		*value = atoi(nbrs[i]);
		node = ft_lstnew(value);
		ft_lstadd_back(&list, node);
		i++;
	}
	printf("Before pushswap:\n");
	ft_lstiter(list, ft_printint);
	ft_pushswap(&list, &listb, argv[1]);
	printf("\nAfter pushswap:\n");
	ft_lstiter(list, ft_printint);
	printf("\n");
	ft_lstclear(&list, free);
	ft_lstclear(&listb, free);
	return (0);
}
