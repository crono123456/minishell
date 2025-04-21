#include "minishell.h"

int	g_trigger;

void	ft_handler(int sig)
{
	if (g_trigger == -1)
		return ((void)(g_trigger = 128 + sig));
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
	if (g_trigger == -3)
	{
		g_trigger = 130;
		write(2, "\n", 1);
		rl_on_new_line();
		close(0);
	}
}

void	ft_signal_event(int	signal, void (*handler) (int))
{
	static struct sigaction	sa;

	sa.sa_handler = handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	if (sigaction(signal, &sa, NULL) == -1)
		exit(1);
}

int	ft_getcwd(char cwd[PATH_MAX])
{
	char	dir[PATH_MAX];
	size_t	size;
	size_t	i;

	if (!getcwd(dir, PATH_MAX))
		return (ft_printf(2,
			"cd: error retrieving current directory:\
 getcwd: cannot access parent directories: No such file\
 or directory\n", NULL), ft_strcpy(cwd, "\\W", 2), 1);
	size = ft_strlen_str(dir, 0);
	if (size != 1)
	{
		while (dir[size - 1] != '/')
			size--;
	}
	else
		size = 0;
	i = 0;
	while (dir[size + i])
	{
		cwd[i] = dir[size + i];
		i++;
	}
	cwd[i] = 0;
	return (1);
}

int	ft_setup_pso(char prompt[PATH_MAX], size_t *i)
{
	char	*home;
	size_t	size;
	char	dir[PATH_MAX];

	if (!ft_getcwd(dir))
		return (0);
	home = ft_get_value(*ft_envirement(), "HOME");
	if (home)
	{
		size = ft_strlen_str(home, 0);
		if (size != 1)
		{
			while (home[size - 1] != '/')
				size--;
		}
		else
			size = 0;
		if (!ft_strcmp_str(dir, &home[size], ft_strlen_str(home, 0) + 1))
			ft_strcpy(dir, "~", 1);
	}
	size = ft_strlen_str(dir, 0);
	ft_strcpy(&prompt[*i], dir, size);
	*i += size;
	return (1);
}

int	ft_treat_ps(char *data, char *prompt)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (data[i])
	{
		if (data[i] == '\\' && data[i + 1] == 'W')
		{
			if (!ft_setup_pso(prompt, &j))
				return (0);
			i++;
		}
		else
		{
			prompt[j] = data[i];
			j++;
		}
		i++;
	}
	prompt[j] = 0;
	return (1);
}

int	ft_routine()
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

int main(int argc, char *argv[], char *arge[])
{
	int			result;
	long		rtn;
	
	(void)argc;
	if (!isatty(0))
		return (ft_printf(2, "minishell: can't detect a tty in stdin\n", NULL), 2);
	ft_clean_collector(7);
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
			break;
	}
	return (rl_clear_history(), ft_stol_ptr(ft_get_value(*ft_envirement(), "?"), &rtn), ft_get_all(NULL, 0, 1),
			ft_destroytable(ft_envirement()), ft_clean_collector(3), rtn % 255);
}
