CC = gcc
CFILES = push_swap.c ft_atoi.c ft_split.c ft_lstadd_back.c ft_lstclear.c ft_lstiter.c ft_lstmap.c ft_lstsize.c ft_lstadd_front.c ft_lstdelone.c ft_lstlast.c ft_lstnew.c ft_atoi.c ft_split.c ft_substr.c ft_strlen.c ft_strncmp.c ft_ranklist.c
OFILES = $(CFILES:.c=.o)
CFLAGS = -g
COMPILE = $(CC) $(CFLAGS)
NAME = libpushswap.a

all: $(NAME)

$(NAME): $(OFILES) $(LIBFT)
	ar rcs $@ $(OFILES)

%.o: %.c
	$(COMPILE) -c $< -o $@

main: main.c $(NAME)
	$(COMPILE) main.c -L. -lpushswap -o $@

clean:
	rm -f $(OFILES)

fclean: clean
	rm -f $(NAME)
	rm -f main

re: fclean all

.PHONY: all test clean fclean re main
