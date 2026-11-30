/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pushswap.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:36:30 by mklegeri          #+#    #+#             */
/*   Updated: 2026/11/27 11:53:53 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>

#ifndef FT_PUSHSWAP_H
# define FT_PUSHSWAP_H

typedef struct s_list
{
	void		*content;
	struct s_list	*next;
	int		range;
}			t_list;

typedef struct s_range
{
	int	min;
	int	max;
}			t_range;

void			ft_swap(t_list **a);
void			ft_push(t_list **a, t_list **b);
void			ft_rotate(t_list **a);
void			ft_rrotate(t_list **a, size_t n);
double			ft_compute_disorder(t_list **a);
void			ft_pushswap(t_list **list, t_list **listb, char *select);
void			ft_ranklist(t_list **a, size_t x, size_t n);
void			ft_lstadd_front(t_list **lst, t_list *new);
void			ft_lstadd_back(t_list **lst, t_list *new);
void			ft_lstdelone(t_list *lst, void (*del)(void *));
void			ft_lstclear(t_list **lst, void (*del)(void *));
void			ft_lstiter(t_list *lst, void (*f)(void *));
t_list			*ft_lstlast(t_list *lst);
t_list			*ft_lstnew(void *content);
t_list			*ft_lstmap(t_list *lst, void *(*f)(void *),
					void (*del)(void *));
unsigned int		ft_lstsize(t_list *lst);
int			ft_atoi(const char *nptr);
int			ft_strncmp(const char *s1, const char *s2, size_t n);
size_t			ft_strlen(const char *s);
char			**ft_split(char const *s, char c);
char			*ft_substr(char const *s, unsigned int start, size_t len);

#endif
