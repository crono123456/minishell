#include "execution.h"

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

	skip = ft_get_shortest(line);
	if (skip)
	{
		tmp = ft_strdup_str(line, skip);
		if (!tmp)
			return (-1);
		ft_printf(fd, "%s", ft_get_value(env, tmp));
		free(tmp);
	}
	else
		write(fd, "$", 1);
	return (skip);
}

int	ft_write_and_expand(t_table *env, int fd, char *line)
{
	size_t	i;
	long	skip;

	i = 0;
	while (line[i])
	{
		if (line[i] == '$')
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
	return (1);
}

static size_t	ft_getlen(char *line, char *file)
{
	size_t	i;
	size_t	j;

	i = ft_strlen_str(line, '\n');
	j = ft_strlen_str(file, 0);
	if (i >= j)
		return (i);
	return (j);
}

int	ft_open_tmp_file(int fd[2], size_t i)
{
	char	number[11];
	char	*file;
	size_t	size;

	size = ft_nbrlen(i);
	ft_itoa(i, number, size);
	file = ft_strjoin_str("/tmp/minishell_heredoc", number, 22, size);
	if (!file)
		return (0);
	fd[1] = open(file, O_RDWR | O_CREAT | O_TRUNC, 0666);
	if (fd[1] == -1)
		return (free(file), 0);
	fd[0] = open(file, O_RDONLY);
	if (fd[0] == -1)
		return (close(fd[1]), free(file), 0);
	return (free(file), 1);
}

int	ft_here_doc(char *limitter, int *in, t_table *env, size_t i)
{
	int		fd[2];
	char	*line;

	if (!ft_open_tmp_file(fd, i))
		return (*in = -1, 0);
	write(1, "> ", 2);
	if (!ft_get_next_line(0, &line))
		return (close(fd[0]), close(fd[1]), *in = -1, 0);
	while (line && ft_strcmp_str(line, limitter, ft_getlen(line, limitter)))
	{
		if (!ft_write_and_expand(env, fd[1], line))
			return (free(line), close(fd[0]), close(fd[1]), *in = -1, 0);
		free(line);
		write(1, "> ", 2);
		if (!ft_get_next_line(0, &line))
			return (close(fd[0]), close(fd[1]), *in = -1, 0);
	}
	return (free(line), close(fd[1]), *in = fd[0], 1);
}
