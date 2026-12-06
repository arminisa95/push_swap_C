/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pushswap.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:36:30 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/02 16:18:00 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PUSHSWAP_H
# define FT_PUSHSWAP_H
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdbool.h>

typedef struct s_list
{
	void			*content;
	struct s_list	*next;
	int				range;
}	t_list;

typedef struct s_range
{
	int	min;
	int	max;
}	t_range;

typedef struct s_count
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
}	t_count;

int				ft_swap(t_list **a);
int				ft_push(t_list **a, t_list **b);
int				ft_rotate(t_list **a);
int				ft_rrotate(t_list **a, size_t n);

void			ft_pushswap(t_list **list, char *select);
void			ft_simp(t_list **a, size_t n, t_count *count);
void			ft_medi(t_list **a, size_t n, t_count *count);
int				ft_compl(t_list **a, size_t n, t_count *count);
int				ft_adaptive(t_list **a, size_t n,
					double disorder, t_count *count);

double			ft_compute_disorder(t_list **a);
void			benchmark(double disorder, t_count count, char *select);
size_t			ft_bitsenbajts(size_t n);
void			ft_lstalign(t_list **a, t_count *count, size_t j, int x);
int				ft_total_ops(t_count *count);
int				ft_rank_comp(t_list *a);
void			ft_refillb(t_list **a, t_list **b,
					size_t lstsize, t_count *count);
void			ft_ranklist(t_list **a, int x, size_t n);
void			ft_lstalign(t_list **a, t_count *count, size_t j, int x);

int				ft_atoi(const char *nptr);
void			ft_lstadd_front(t_list **lst, t_list *new);
void			ft_lstadd_back(t_list **lst, t_list *new);
void			ft_lstdelone(t_list *lst, void (*del)(void *));
void			ft_lstclear(t_list **lst, void (*del)(void *));
void			ft_lstiter(t_list *lst, void (*f)(void *));
t_list			*ft_lstlast(t_list *lst);
t_list			*ft_lstnew(void *content);
t_list			*ft_lstmap(t_list *lst, void *(*f)(void *),
					void (*del)(void *));
unsigned int	ft_lstsize(t_list *lst);
int				ft_strncmp(const char *s1, const char *s2, size_t n);
size_t			ft_strlen(const char *s);
size_t			ft_sqrt(size_t n);
int				ft_totops(t_count *count);
char			**ft_split(char const *s, char c);
char			*ft_substr(char const *s, unsigned int start, size_t len);

#endif
