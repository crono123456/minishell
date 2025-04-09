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

int	ft_execute(t_data *data, t_table **env)
{
	t_collector	collector;

	collector.chunks = NULL;
	if (!ft_convert_to_chunks(data, &collector.chunks))
		return (0);
	ft_execute_chunks(collector, env);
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

int main(int argc, char *argv[], char *arge[])
{
	t_table		**env;
	t_data		*data;
	char	*str;
	t_others	*o;
	
	(void)argc;
	rl_catch_signals = 0;
	ft_signal_event(SIGINT, ft_handler);
	ft_signal_event(SIGQUIT, ft_handler);
	g_trigger = 0;
	env = ft_envirement();
	if (!ft_get_envirement(arge) || !ft_adddefault(env, argv[0]))
		return (ft_destroytable(env), 1);
	o = NULL;
	while (1)
	{
		g_trigger = -1;
		str = readline(ft_get_value(*env, "PS1"));
		g_trigger = 0;
		if (!str)
		{
			ft_printf(1, "exit\n");
			break ;
		}
		if (*str)
			add_history(str);
		if (!ft_get_comands(str, &data, env, &o))
		{
			return (rl_clear_history(), ft_get_all(NULL, 0, 1)
				, ft_destroytable(env), 1);
		}
		free(str);
		if (data)
			ft_execute(data, env);
		ft_get_all(NULL, 0, 1);
	}
	rl_clear_history();
	ft_get_all(NULL, 0, 1);
	ft_destroytable(env);
}
