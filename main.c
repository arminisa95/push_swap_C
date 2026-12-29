/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 15:59:49 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/29 00:00:00 by arimamov         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

static int	ft_addnum(char *arg, t_list **list)
{
	int		*value;
	t_list	*node;

	value = malloc(sizeof(int));
	if (!value)
		return (0);
	*value = ft_atoi(arg);
	node = ft_lstnew(value);
	if (!node)
	{
		free(value);
		return (0);
	}
	ft_lstadd_back(list, node);
	return (1);
}

static int	ft_parseargs(char **argv, t_list **list, t_count *flags)
{
	while (*argv)
	{
		if (ft_strisnbr(*argv) && ft_intinrange(*argv))
		{
			if (!ft_addnum(*argv, list))
				return (0);
		}
		else if (ft_strncmp(*argv, "--simple", 8) == 0)
			flags->strat = "Simple / O(n2)";
		else if (ft_strncmp(*argv, "--medium", 8) == 0)
			flags->strat = "Medium / O(n√n)";
		else if (ft_strncmp(*argv, "--complex", 9) == 0)
			flags->strat = "Complex / O(n log n)";
		else if (ft_strncmp(*argv, "--adaptive", 10) == 0)
			flags->strat = "Adaptive";
		else if (ft_strncmp(*argv, "--bench", 7) == 0)
			flags->bench = true;
		else
			return (0);
		argv++;
	}
	return (1);
}

static bool	ft_dupechk(t_list *list)
{
	t_list	*tmp;

	while (list)
	{
		tmp = list->next;
		while (tmp)
		{
			if (*(int *)list->content == *(int *)tmp->content)
				return (true);
			tmp = tmp->next;
		}
		list = list->next;
	}
	return (false);
}

void	ft_putstdout(const char *str, size_t len)
{
	write(1, str, len);
}

int	main(int argc, char **argv)
{
	t_count	count;
	t_list	*list;

	if (argc < 2)
		return (0);
	count = (t_count){0};
	count.strat = "Adaptive";
	list = NULL;
	if (!ft_parseargs(argv + 1, &list, &count) || ft_dupechk(list))
	{
		ft_lstclear(&list, free);
		write(2, "Error\n", 6);
		return (1);
	}
	ft_pushswap(&list, &count, count.strat[0]);
	ft_lstclear(&list, free);
	return (0);
}
