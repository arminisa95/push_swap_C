/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pushswap.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mklegeri <mklegeri@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 17:36:30 by mklegeri          #+#    #+#             */
/*   Updated: 2026/12/15 16:52:19 by mklegeri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PUSHSWAP_H
# define FT_PUSHSWAP_H
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdarg.h>
# include <stdbool.h>

typedef struct s_list
{
	void			*content;
	struct s_list	*next;
	int				range;
}	t_list;

typedef struct s_count
{
	int		sa;
	int		sb;
	int		ss;
	int		pa;
	int		pb;
	int		ra;
	int		rb;
	int		rr;
	int		rra;
	int		rrb;
	int		rrr;
	bool	bench;
	char	*strat;
}	t_count;

typedef struct s_radix
{
	t_list		**main;
	t_list		**scratch;
	t_count		*count;
	size_t		m;
	size_t		lo;
	size_t		hi;
	bool		swapped;
	bool		desc;
}	t_radix;

typedef int		(*t_handler)(va_list *, int *count, int fd);

int				ft_swap(t_list **a);
int				ft_push(t_list **a, t_list **b);
int				ft_rotate(t_list **a);
int				ft_rrotate(t_list **a, size_t n);
int				ft_atoi(const char *nptr);
bool			ft_intinrange(const char *s);
int				ft_printf(int fd, const char *input, ...);
int				ft_handlechr(va_list *args, int *count, int fd);
int				ft_handlestr(va_list *args, int *count, int fd);
int				ft_handleptr(va_list *args, int *count, int fd);
int				ft_handledig(va_list *args, int *count, int fd);
int				ft_handleuint(va_list *args, int *count, int fd);
int				ft_handlehexup(va_list *args, int *count, int fd);
int				ft_handlehexlow(va_list *args, int *count, int fd);
int				ft_handlepercent(va_list *args, int *count, int fd);
int				ft_handledouble(va_list *args, int *count, int fd);
double			ft_compute_disorder(t_list **a);
size_t			ft_bitlength(unsigned int value);
void			ft_putnbr_fd(int n, int fd);
void			ft_assign_ranks(t_list **a, size_t n);
void			ft_radixbits(t_radix *r);
void			ft_pushswap(t_list **list, t_count *count, char select);
void			ft_simp(t_list **a, size_t n, t_count *count);
void			ft_medi(t_list **a, size_t n, t_count *count);
void			ft_compl(t_list **a, size_t n, t_count *count);
void			ft_adaptive(t_list **a, size_t n, double disorder,
					t_count *count);
void			ft_lstadd_front(t_list **lst, t_list *new);
void			ft_lstadd_back(t_list **lst, t_list *new);
void			ft_lstdelone(t_list *lst, void (*del)(void *));
void			ft_lstclear(t_list **lst, void (*del)(void *));
void			ft_lstiter(t_list *lst, void (*f)(void *));
void			ft_putstdout(const char *str, size_t len);
t_list			*ft_lstlast(t_list *lst);
t_list			*ft_lstnew(void *content);
t_list			*ft_lstmap(t_list *lst, void *(*f)(void *),
					void (*del)(void *));
unsigned int	ft_lstsize(t_list *lst);
int				ft_strncmp(const char *s1, const char *s2, size_t n);
size_t			ft_strlen(const char *s);
size_t			ft_countdigits(long n);
char			*ft_substr(char const *s, unsigned int start, size_t len);
bool			ft_strisnbr(const char *s);

#endif
