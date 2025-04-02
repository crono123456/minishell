#include "minishell.h"
int	g_current_pid;

void	ft_handler(int sig)
{
	(void)sig;
	if (g_current_pid != 0)
		kill(g_current_pid, SIGINT);
	printf("\n");
	rl_on_new_line();
	rl_replace_line("", 0);           // Clear the input line
	rl_redisplay();
}

int	ft_execute(t_data *data, t_table **env)
{
	t_data_chunc	*chuncs;

	chuncs = NULL;
	if (!ft_convert_to_chuncs(data, &chuncs))
		return (0);
	ft_execute_chuncs(chuncs, env);
	return (1);
}

void	ft_signal_event(int	signal, void (*handler) (int))
{
	struct sigaction	sa;

	sa.sa_handler = handler;
	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGQUIT);
	sa.sa_flags = 0;
	if (sigaction(signal, &sa, NULL) == -1)
		exit(1);
}

int main(int argc, char *argv[], char *arge[])
{
	(void)argc;
	t_table		**env;
	t_data		*data;
	char	*str;
	t_others	*o;

	ft_signal_event(SIGINT, ft_handler);
	ft_signal_event(SIGQUIT, SIG_IGN);
	g_current_pid = 0;
	env = ft_envirement();
	if (!ft_get_envirement(arge, env) || !ft_adddefault(env, argv[0]))
		return (ft_destroytable(*env), 1);
	o = NULL;
	while (1)
	{
		str = readline(ft_get_value(*env, "PS1"));
		if (!str)
		{
			ft_printf(1, "exit\n");
			break;
		}
		if (*str)
			add_history(str);
		if (!ft_get_comands(str, &data, env, &o))
			return (1);
		if (data)
			ft_execute(data, env);
		ft_get_all(NULL, 0, 1);
		free(str);
	}
	
	ft_destroytable(*env);
}
