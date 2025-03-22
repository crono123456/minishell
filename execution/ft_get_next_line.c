#include "execution.h"

static long	ft_read(int fd, char *holder, char **nl)
{
	long	bytes;

	bytes = read(fd, holder, BUFFER_SIZE);
	if (bytes == -1)
		return (-1);
	holder[bytes] = 0;
	*nl = ft_strchr_str(holder, ft_strlen_str(holder, 0), '\n');
	return (bytes);
}

static int	ft_get_and_store_data(char **line,
		char *holder, char **rest, char *nl)
{
	char	*tmp;

	tmp = ft_strjoin_str(*line, holder, ft_strlen_str(*line, 0), nl - holder + 1);
	if (!tmp)
		return (*rest = NULL, 0);
	free(*line);
	*line = tmp;
	if (holder[nl - holder + 1])
	{
		*rest = ft_strdup_str(nl + 1, ft_strlen_str(nl + 1, 0));
		free(holder);
		if (!(*rest))
			return (0);
	}
	else
	{
		free(holder);
		*rest = NULL;
	}
	return (1);
}

static int	ft_fetch_line(int fd, char **line, char **rest)
{
	char	*tmp;
	char	*holder;
	long	bytes;
	char	*nl;

	holder = malloc(BUFFER_SIZE + 1UL);
	if (!holder)
		return (0);
	bytes = ft_read(fd, holder, &nl);
	if (bytes == -1)
		return (free(holder), 0);
	while (bytes > 0 && !nl)
	{
		tmp = ft_strjoin_str(*line, holder, ft_strlen_str(*line, 0), ft_strlen_str(holder, 0));
		if (!tmp)
			return (free(holder), 0);
		free(*line);
		*line = tmp;
		bytes = ft_read(fd, holder, &nl);
		if (bytes == -1)
			return (free(holder), 0);
	}
	if (nl)
		return (ft_get_and_store_data(line, holder, rest, nl));
	return (free(holder), 1);
}

int	ft_get_next_line(int fd, char **line)
{
	static char	*rest;
	char		*nl;

	*line = NULL;
	if (fd < 0)
		return (free(rest), rest = NULL, 0);
	if (rest)
	{
		nl = ft_strchr_str(rest, ft_strlen_str(rest, 0), '\n');
		if (nl)
		{
			if (!ft_get_and_store_data(line, rest, &rest, nl))
				return (free(*line), *line = NULL, free(rest), rest = NULL, 0);
			return (1);
		}
		*line = ft_strdup_str(rest, ft_strlen_str(rest, 0));
		free(rest);
		rest = NULL;
		if (!*line)
			return (0);
	}
	if (!ft_fetch_line(fd, line, &rest))
		return (free(*line), *line = NULL, free(rest), rest = NULL, 0);
	return (1);
}
