#include "execution.h"

int	ft_openin(char *file, int isdoc, int *in, int hd)
{
	int		fd;

	if (*in >= 0)
		close(*in);
	if (isdoc)
		fd = hd;
	else
		fd = open(file, O_RDONLY);
	if (fd == -1)
		ft_printf(2, "minishell: %s: No such file or directory\n", file);
	return (*in = fd, 1);
}

int	ft_openout(char *file, int isappend, int *out)
{
	if (*out >= 0)
		close(*out);
	if (isappend)
		*out = open(file, O_WRONLY | O_CREAT | O_APPEND,
				S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
	else
		*out = open(file, O_WRONLY | O_CREAT | O_TRUNC,
				S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
	if (*out == -1)
		ft_printf(2, "minishell: %s: No such file or directory\n", file);
	return (1);
}

int	ft_openio(int io[2], int hd[17], t_data *data)
{
	int res;
	size_t	i;

	i = 0;
	while (hd[i] == -2)
		i++;
	res = 1;
	while (data && data->type != 7)
	{
		if (data->type == 4)
		{
			res = ft_openin(data->content, data->type - 3, &io[0], hd[i]);
			hd[i] = -2;
			i++;
		}
		else if (data->type == 3)
			res = ft_openin(data->content, data->type - 3, &io[0], -1);
		else if (data->type == 5 || data->type == 6)
			res = ft_openout(data->content, data->type - 5, &io[1]);
		if (!res)
			return (0);
		if (io[0] == -1)
			return (1);
		data = data->next;
	}
	return (1);
}
