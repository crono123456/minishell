/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:51:47 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/03 14:28:31 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_trigger;

static void	ft_handler(int sig)
{
	if (g_trigger == -1)
		return (write(2, "\n", 1), (void)(g_trigger = 128 + sig));
	if (sig == SIGQUIT)
		return ;
	if (g_trigger == -2)
	{
		rl_replace_line("", 0);
		write(2, "^C\n", 3);
		rl_on_new_line();
		rl_redisplay();
		if (!ft_addcopy_to_env("?", "130", 0))
			exit(2);
	}
	else if (g_trigger == -3)
	{
		g_trigger = 130;
		write(2, "\n", 1);
		rl_on_new_line();
		ft_close(0);
	}
	else if (g_trigger == -4)
		(write(2, "\n", 1), g_trigger = 130);
}

static void	ft_signal_event(int signal, void (*handler) (int))
{
	static struct sigaction	sa;

	sa.sa_handler = handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	if (sigaction(signal, &sa, NULL) == -1)
		exit(1);
}

static int	ft_routine(void)
{
	char		*str;
	char		prompt[PATH_MAX];

	if (!ft_treat_ps(ft_get_value(*ft_envirement(), "PS1"), prompt))
		return (0);
	g_trigger = -2;
	str = readline(prompt);
	g_trigger = 0;
	if (!ft_treat_prompt(str))
		return (0);
	return (1);
}

static int	ft_check_tty(void)
{
	if (!isatty(0))
		return (ft_printf(2,
				"minishell: can't detect a tty in stdin or stdout\n", NULL), 0);
	if (!isatty(1))
		return (0);
	return (1);
}

int	main(int argc, char *argv[], char *arge[])
{
	int			result;
	long		rtn;

	(void)argc;
	if (!ft_check_tty())
		return (2);
	rtn = 0;
	rl_catch_signals = 0;
	ft_signal_event(SIGINT, ft_handler);
	ft_signal_event(SIGQUIT, ft_handler);
	g_trigger = 0;
	if (!ft_get_envirement(arge) || !ft_adddefault(ft_envirement(), argv[0]))
		return (ft_destroytable(ft_envirement()), 1);
	while (1)
	{
		result = ft_routine();
		if (result <= 0)
			break ;
		ft_get_all(NULL, 0, 1);
	}
	return (rl_clear_history(), ft_stol_ptr(ft_get_value(*ft_envirement(), "?"),
			&rtn), ft_get_all(NULL, 0, 1),
		ft_destroytable(ft_envirement()), ft_clean_collector(7), rtn % 255);
}
