RSRC    =	ft_get_commands.c \
        	ft_get_env.c      \
        	ft_print_error.c  \
        	ft_init.c         \
        	ft_name.c         \
        	ft_new_list.c     \
        	ft_add_list_back.c\
        	ft_strjoin.c      \
        	ft_str_utils.c    \
			ft_separate_env.c \
			ft_all_p.c \
			ft_token.c \
			ft_get_str_pars.c \
			check_env.c \
			checks.c \
			ft_pars_env.c \
			ft_get_command_utils.c \
			ft_str_help_pars.c

FENV =	envirement/c_table.c \
		envirement/c_table_utils.c \
		envirement/envirement.c \
		envirement/ft_shell_level.c \
		envirement/envirement_utils.c

FSTR =	str/ft_str_utils.c \
		str/ft_str.c \
		str/ft_split.c

ORSRC = ${RSRC:.c=.o}
OSTR = $(FSTR:.c=.o)
OENV = $(FENV:.c=.o)

CFLAGS = -Wall -Wextra -Werror #-fsanitize=address

NAME = minishell

all: $(NAME)

$(NAME): minishell.c $(ORSRC) $(OSTR) $(OENV)
	cc $(CFLAGS) $^  -lreadline -o $@

%.o:%.c minishell.h
	cc $(CFLAGS) -c $< -o $@

clean:
	rm -f $(ORSRC) $(OSTR) $(OENV)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: clean