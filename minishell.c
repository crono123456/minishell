#include "minishell.h"

int	g_trigger;

void	ft_handler(int sig)
{
	if (g_trigger == 0)
		return ((void)(g_trigger = sig));
	if (sig == SIGQUIT)
		return ;
	rl_replace_line("", 0);
	write(0, "^C\n", 3);
	rl_on_new_line();
	rl_redisplay();
}

int	ft_execute(t_data *data)
{
	t_collector	*collector;

	collector = ft_get_collector();
	if (!ft_convert_to_chunks(data, &collector->chunks))
		return (0);
	if (!ft_execute_chunks())
		return (ft_destroy_chunks(collector->chunks), 0);
	ft_destroy_chunks(collector->chunks);
	collector->chunks = NULL;
	return (1);
}

void	ft_signal_event(int	signal, void (*handler) (int))
{
	static struct sigaction	sa;

	sa.sa_handler = handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	if (sigaction(signal, &sa, NULL) == -1)
		exit(1);
}
int	ft_treat_prompt(char *str)
{
	t_data		*data;
	t_others 	*o;

	if (!str)
		return (ft_printf(1, "exit\n"), 0);
	if (*str)
		add_history(str);
	if (!ft_get_comands(str, &data, ft_envirement(), &o))
		return (free(str), -1);
	free(str);
	if (!data)
		return (1);
	if (!ft_execute(data))
		return (0);
	ft_get_all(NULL, 0, 1);
	return (1);
}
int	ft_routine()
{
	char		*str;

	g_trigger = -1;
	str = readline(ft_get_value(*ft_envirement(), "PS1"));
	g_trigger = 0;
	if (!ft_treat_prompt(str))
		return (0);
	return (1);
}

int main(int argc, char *argv[], char *arge[])
{
	int			result;
	int			rtn;
	
	(void)argc;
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
		{
			if (result == -1)
				rtn = 1;
			break;
		}
	}
	return (rl_clear_history(), ft_get_all(NULL, 0, 1),
			ft_destroytable(ft_envirement()), rtn);
}
