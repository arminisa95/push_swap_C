/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 15:59:49 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/21 16:04:02 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_pushswap.h"

static void	ft_printint(void *content)
{
	ft_printf(1, "%d\n", *(int *)content);
}

static int	ft_parseargs(char **argv, t_list **list, t_count *flags)
{
	int	*value;

	while (*argv)
	{
		if (ft_strisnbr(*argv))
		{
			value = malloc(sizeof(int));
			*value = ft_atoi(*argv);
			ft_lstadd_back(list, ft_lstnew(value));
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

void	ft_putstdout(const char *str, size_t len, bool bench)
{
	if (!bench)
		write(1, str, len);
}

int	main(int argc, char **argv)
{
	t_count	count;
	int		i;
	t_list	*list;

	if (argc < 2)
		return (1);
	count.strat = "Adaptive";
	count.bench = false;
	list = NULL;
	if (!(ft_parseargs(argv + 1, &list, &count)) || ft_dupechk(list))
		return (write(2, "Error\n", 6), 0);
//	ft_printf(1, "Before pushswap:\n___________________________________________________________\n");
//	ft_lstiter(list, ft_printint);
	ft_pushswap(&list, &count, count.strat[0]);
//	ft_printf(1, "\nAfter pushswap:\n");
//	ft_lstiter(list, ft_printint);
	ft_printf(1, "\n");
	ft_lstclear(&list, free);
	return (0);
}
