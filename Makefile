CFLAGS = -Wall -Wextra -Werror

NAME = minishell

FENV =	envirement/c_table.c \
		envirement/c_table_utils.c \
		envirement/envirement.c \
		envirement/ft_shell_level.c \
		envirement/envirement_utils.c

FSTR =	str/ft_str_utils.c \
		str/ft_str.c \
		str/ft_split.c

FWDCD = wildcard/ft_pattern_utils.c \
		wildcard/ft_slash_utils_a.c \
		wildcard/ft_slash_utils_b.c \
		wildcard/wildcard.c

OWDCD = $(FWDCD:.c=.o)
OSTR = $(FSTR:.c=.o)
OENV = $(FENV:.c=.o)

all: $(NAME)

$(NAME): minishell.c $(OSTR) $(OWDCD) $(OENV)
	cc $(FLAGS) -fsanitize=address $^ -o $@

$(OWDCD): %.o: %.c wildcard/wildcard.h str/ft_str.h
	cc $(CFLAGS) -c $< -o $@

$(OENV): %.o: %.c envirement/envirement.h str/ft_str.h
	cc $(CFLAGS) -c $< -o $@

$(OSTR): %.o: %.c str/ft_str.h
	cc $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OWDCD) $(OSTR) $(OENV)

fclean: clean
	rm -f $(NAME) $(NAME).leaks.txt

re: fclean all