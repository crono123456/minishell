CFLAGS = -Wall -Wextra -Werror

NAME = minishell

FWDCD = wildcard/ft_pattern_utils.c \
		wildcard/ft_slash_utils_a.c \
		wildcard/ft_slash_utils_b.c \
		wildcard/ft_str_utils.c \
		wildcard/ft_str.c \
		wildcard/wildcard.c

OWDCD = $(FWDCD:.c=.o)

$(NAME): minishell.c $(OWDCD)
	cc $(FLAGS) $^ -o $@

$(OWDCD): %.o: %.c wildcard/wildcard.h
	cc $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OWDCD)

fclean: clean
	rm -f $(NAME)

re: fclean all