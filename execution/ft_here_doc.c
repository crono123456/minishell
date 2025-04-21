#include "execution.h"

extern int	g_trigger;

size_t	ft_get_shortest(char *line)
{
	size_t	i;

	i = 0;
	while (line[i])
	{
		if (i == 0 && ((line[i] >= '0' && line[i] <= '9')
				|| line[i] == '-' || line[i] == '?'
				|| line[i] == '*' || line[i] == '$'))
			return (1);
		if (!((line[i] >= '0' && line[i] <= '9')
				|| (line[i] >= 'A' && line[i] <= 'Z')
				|| (line[i] >= 'a' && line[i] <= 'z')
				|| line[i] == '_'))
			break ;
		i++;
	}
	return (i);
}

long	ft_expand(t_table *env, int fd, char *line)
{
	size_t	skip;
	char	*tmp;
	char	*msg;

	skip = ft_get_shortest(line);
	if (skip)
	{
		tmp = ft_strdup_str(line, skip);
		if (!tmp)
			return (-1);
		msg = ft_get_value(env, tmp);
		ft_printf(fd, "%s", &msg);
		free(tmp);
	}
	else
		write(fd, "$", 1);
	return (skip);
}

int	ft_write_and_expand(t_table *env, int fd, char *line, int expand)
{
	size_t	i;
	long	skip;

	i = 0;
	while (line[i])
	{
		if (expand && line[i] == '$')
		{
			skip = ft_expand(env, fd, &line[i + 1]);
			if (skip == -1)
				return (0);
			i += skip;
		}
		else
			write(fd, &line[i], 1);
		i++;
	}
	write(fd, "\n", 1);
	return (1);
}

int	ft_remove_quotes(char **limitter)
{
	size_t	size;

	size = ft_strlen_str(*limitter, 0);
	if (!ft_strchr_str(*limitter, size, '"') && !ft_strchr_str(*limitter, size, '\''))
		return (1);
	if (!ft_strdup_str_env(*limitter, size, 0, limitter))
		return (-1);
	return (0);
}

int	ft_open_tmp_file(int fd[2], char **tmp, size_t i)
{
	char	number[11];
	size_t	size;

	size = ft_nbrlen(i + 1);
	ft_itoa(i + 1, number, size);
	*tmp = ft_strjoin_str("/tmp/minishell_heredoc", number, 22, size);
	if (!*tmp)
		return (0);
	fd[1] = open(*tmp, O_RDWR | O_CREAT | O_TRUNC, 0644);
	if (fd[1] == -1)
		return (0);
	fd[0] = open(*tmp, O_RDONLY);
	if (fd[0] == -1)
		return (close(fd[1]), 0);
	return (1);
}

int	ft_here_doc(char *limitter, int *in, char **tmp, size_t i)
{
	int		fd[2];
	char	*line;
	int		expand;
	int		pid;
	int		result;

	expand = ft_remove_quotes(&limitter);
	if (expand == -1)
		return (*in = -1, 0);
	if (!ft_open_tmp_file(fd, tmp, i))
		return (*in = -1, 0);
	pid = fork();
	if (pid == -1)
		return (0);
	if (pid == 0)
	{
		*in = -2;
		ft_clean_collector(3);
		rl_catch_signals = 1;
		g_trigger = -3;
		close(fd[0]);
		line = readline("> ");
		while (line && ft_strcmp_str(line, limitter, ft_strlen_str(line, 0) + 1))
		{
			if (!ft_write_and_expand(*ft_envirement(), fd[1], line, expand))
				return (free(line), close(fd[1]), 0);
			free(line);
			line = readline("> ");
		}
		(close(fd[1]), ft_get_all(NULL, 0, 1), ft_destroytable(ft_envirement()), ft_get_collector()->delete_hd = 0, ft_clean_collector(7), rl_clear_history());
		if (g_trigger == 130)
			(exit(130));
		if (!line)
			ft_printf(2, "bash: warning: here-document delimited by end-of-file (wanted `%s')\n", &limitter);
		exit(0);
	}
	wait(&result);
	result = WEXITSTATUS(result);
	if (result == 130)
		return (close(fd[0]), close(fd[1]), *in = -1, result);
	return (close(fd[1]), *in = fd[0], 1);
}
