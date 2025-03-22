#include "parsing.h"

int	ft_end(char **new, int i, int j)
{
	(*new)[i] = 0;
	if (!(*new)[0] && !j)
		return (0);
	return (1);
}

int	ft_fill(char *str, size_t size, char c, char **new)
{
	size_t	i;
	size_t	l;
	size_t	j;

	i = 0;
	j = 0;
	l = 0;
	while (str[i + j + l] && i < size)
	{
		if (((str[i + j + l] == '$' && str[i + j + 1 + l] == c
					&& l == 0 && c == '"')
				|| (str[i + j + l] == '$' && str[i + j + 1 + l] == c
					&& l == 0 && c == '\''))
			|| (str[i + j + l] && str[i + j + l] == c))
			l++;
		while (str[i + j + l] && str[i + j + l] == c)
			j++;
		if (!str[i + l + j] || ((i + l + j) >= (size - 1) && str[i + l + j] == ' '))
			break ;
		(*new)[i] = str[i + j + l];
		i++;
	}
	if (ft_end(new, i, j) == 0)
		return (0);
	return (i + 1);
}

char	*ft_strdup_pars(char *str, size_t size, size_t i, char c)
{
	char	*new;
	size_t	j;
	size_t	l;

	l = 0;
	j = 0;
	if (!str)
		return (0);
	while (str[i + j] && ft_space(str[i + j]) && j < size)
		j++;
	while (str[i + l + j] && i < size)
	{
		if ((str[i] == c) || ((str[i + j + l] == '$' && str[i + j + 1 + l] == c
			&& l == 0 && c == '"')
		|| (str[i + j + l] == '$' && str[i + j + 1 + l] == c
			&& l == 0 && c == '\'')))
			l++;
		if (!str[i + l + j] || ((i + l + j) >= (size - 1) && str[i + l + j] == ' '))
			break ;
		i++;
	}
	if (!ft_get_all((void **)&new, ((size - l - j) + 1), 0))
		return (0);
	if (!str[j])
		return (0);
	l = ft_fill(&str[j], (size - l - j), c, &new);
	if (l == 0)
		return (0);
	return (new);
}
