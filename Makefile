CC = cc
CFLAGS = -Wall -Wextra -Werror
NAME = push_swap
SRCS = main.c push_swap.c ft_simp.c ft_medi.c ft_compl.c \
	ft_stackoperations.c ft_atoi.c ft_strisnbr.c ft_strlen.c \
	ft_strncmp.c ft_substr.c ft_printf.c ft_handlechrs.c \
	ft_handlenbrs.c ft_handlehex.c ft_handledouble.c \
	ft_lstadd_back.c ft_lstadd_front.c ft_lstclear.c \
	ft_lstdelone.c ft_lstiter.c ft_lstlast.c ft_lstmap.c \
	ft_lstnew.c ft_lstsize.c ft_rank.c ft_radix.c

all: $(NAME)

$(NAME): $(SRCS) ft_pushswap.h
	$(CC) $(CFLAGS) $(SRCS) -o $(NAME)

clean:
	rm -f *.o

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
