CC = gcc
CFILES = push_swap.c ft_stackoperations.c ft_simp.c ft_medi.c ft_compl.c ft_atoi.c ft_lstadd_back.c ft_lstclear.c ft_lstiter.c ft_lstmap.c ft_lstsize.c ft_lstadd_front.c ft_lstdelone.c ft_lstlast.c ft_lstnew.c ft_atoi.c ft_substr.c ft_strlen.c ft_strncmp.c ft_ranklist.c ft_printf.c ft_handlechrs.c ft_handlenbrs.c ft_handlehex.c ft_handledouble.c ft_strisnbr.c
OFILES = $(CFILES:.c=.o)
CFLAGS = -g -O0
COMPILE = $(CC) $(CFLAGS)
NAME = libpushswap.a

all: $(NAME) main

$(NAME): $(OFILES) $(LIBFT)
	ar rcs $@ $(OFILES)

%.o: %.c
	$(COMPILE) -c $< -o $@

main: main.c $(NAME)
	$(COMPILE) main.c -L. -lpushswap -o push_swap

clean:
	rm -f $(OFILES)

fclean: clean
	rm -f $(NAME)
	rm -f main

re: fclean all

.PHONY: all test clean fclean re main
