CC = gcc
CFILES = push_swap.c ft_ps_sel.c ft_ps_utils.c ft_ps_utils2.c \
	$(wildcard ps_utils/*.c)
OFILES = $(CFILES:.c=.o)
CFLAGS = -g -O0 -I.
COMPILE = $(CC) $(CFLAGS)
NAME = libpushswap.a

all: $(NAME)

$(NAME): $(OFILES) $(LIBFT)
	ar rcs $@ $(OFILES)

%.o: %.c ft_pushswap.h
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
