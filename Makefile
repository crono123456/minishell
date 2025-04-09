CFLAGS = -Wall -Wextra -Werror

NAME = minishell

FPRS    =	parsing/str_pars/ft_get_commands.c \
        	parsing/expanding/ft_get_from_env.c \
        	parsing/str_pars/ft_print_error.c \
        	parsing/str_pars/ft_init.c \
        	parsing/str_pars/ft_new_list.c \
        	parsing/str_pars/ft_add_list_back.c \
        	parsing/str_pars/ft_strjoin.c \
        	parsing/str_pars/ft_str_utils.c \
			parsing/expanding/ft_separate_env.c \
			parsing/str_pars/ft_all_p.c \
			parsing/str_pars/ft_token.c \
			parsing/expanding/check_env.c \
			parsing/str_pars/checks.c \
			parsing/expanding/ft_pars_env.c \
			parsing/str_pars/ft_get_command_utils.c \
			parsing/str_pars/ft_str_help_pars.c \
			parsing/expanding/ft_pars_env_utils.c \
			parsing/str_pars/ft_get_comm_pa_utils.c \
			parsing/str_pars/ft_get_comm_pa.c \
			parsing/str_pars/ft_other_cheks.c \
			parsing/str_pars/ft_add_between.c

FEXEC = execution/c_command.c \
		execution/c_data_chunk.c \
		execution/execution.c \
		execution/ft_get_next_line.c \
		execution/ft_here_doc.c \
		execution/ft_in_and_out.c \
		execution/ft_check_command.c \
		execution/execution_utils_a.c \
		execution/c_collector.c

FENV =	envirement/c_table.c \
		envirement/c_table_utils.c \
		envirement/envirement.c \
		envirement/ft_shell_level.c \
		envirement/envirement_utils.c \
		envirement/envirement_print.c

FSTR =	str/ft_str_utils.c \
		str/ft_str.c \
		str/ft_split.c \
		str/ft_printf.c \
		str/ft_nbr.c

FWDCD = wildcard/ft_pattern_utils.c \
		wildcard/ft_slash_utils_a.c \
		wildcard/ft_slash_utils_b.c \
		wildcard/wildcard.c

OWDCD = $(FWDCD:.c=.o)
OSTR = $(FSTR:.c=.o)
OENV = $(FENV:.c=.o)
OEXEC = $(FEXEC:.c=.o)
OPRS = $(FPRS:.c=.o)

all: $(NAME)

$(NAME): minishell.c $(OSTR) $(OWDCD) $(OENV) $(OEXEC) $(OPRS)
	cc $(FLAGS) $^ -lreadline -o $@

$(OWDCD): %.o: %.c wildcard/wildcard.h str/ft_str.h
	cc $(CFLAGS) -c $< -o $@

$(OENV): %.o: %.c envirement/envirement.h str/ft_str.h
	cc $(CFLAGS) -c $< -o $@

$(OEXEC): %.o: %.c execution/execution.h envirement/envirement.h str/ft_str.h
	cc $(CFLAGS) -c $< -o $@

$(OPRS): %.o: %.c parsing/parsing.h envirement/envirement.h str/ft_str.h
	cc $(CFLAGS) -c $< -o $@

$(OSTR): %.o: %.c str/ft_str.h
	cc $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OWDCD) $(OSTR) $(OENV) $(OEXEC) $(OPRS)

fclean: clean
	rm -f $(NAME) $(NAME).leaks.txt

re: fclean all
