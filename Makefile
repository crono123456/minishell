CFLAGS = -Wall -Wextra -Werror

NAME = minishell

all: $(NAME)

$(NAME): minishell.c
	cc $(CFLAGS) $^  -lreadline -o $@

fclean:
	rm -f $(NAME)

re: fclean all