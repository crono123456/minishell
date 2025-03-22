#include "parsing.h"

void	ft_remove_qoutes(char *str, size_t size, char **dest)
{
	size_t	i;
	size_t	l;
	char	c;
	int		n;

	i = 0;
	l = 0;
	n = 0;
	c = 0;
	while (str[i] && i < size)
	{
		c = ft_get_qout(str[i]);
		if (c != 0)
		{
			if (c != ')')
				i++;
			while (str[i] && i < size)
			{
				if (str[i] == '(')
					n++;
				if ((str[i] == c && c != ')' && n == 0) || !str[i])
				{
					if (c != ')')
						i++;
					break ;
				}
				if (n != 0 && str[i] == '(')
					n--;
				(*dest)[l++] = str[i++];
			}
			c = 0;
		}
		else
		{
			if (!str[i])
				break ;
			(*dest)[l++] = str[i++];
		}
		if (!str[i])
			break ;
	}
	(*dest)[l] = 0;
}

char	*ft_strdup_str_env(char *str, size_t size, size_t i)
{
	char	c;
	size_t	l;
	char	*dest;

	c = 0;
	l = 0;
	while (str[i] && i < size)
	{
		c = ft_get_qout(str[i]);
		if (c != 0)
		{
			if (c != ')')
			{
				l += 2;
				i++;
			}
			while (str[i] && str[i] != c)
				i++;
			c = 0;
		}
		i++;
	}
	if (!ft_get_all((void **)&dest, ((ft_strlen(str) - l) + 1), 0))
		return (0);
	ft_remove_qoutes(str, size, &dest);
	return (dest);
}

int	ft_get_str_env(char	*rtn, t_data **data, size_t n)
{
	char	*str;
	t_data	*new;

	str = ft_strdup_str_env(rtn, n, 0);
	if (!str)
		return (0);
	new = ft_new_list(str, 0);
	if (!new)
		return (0);
	ft_add_list_back(data, new);
	return (1);
}

void	ft_get_end(size_t *first, size_t *i, char *rtn, char c)
{
	size_t	position;

	position = 0;
	*first = *i;
	while (rtn[(*i)] && !ft_space(rtn[(*i)]))
	{
		c = ft_get_qout(rtn[(*i)]);
		if (c != '\0')
		{
			position = ft_get_position(&rtn[++(*i)], c, 0, 0);
			while (rtn[(*i)] && position > 0)
			{
				(*i)++;
				position--;
			}
		}
		if (!rtn[(*i)])
			break ;
		(*i)++;
	}
}

char	*ft_strdup_e(char *str, size_t size, char c)
{
	char	*dest;
	size_t	i;
	size_t	l;

	i = 0;
	l = 0;
	while (str[i]  && i < size)
	{
		if (((str[i + l] == '$' && str[i + 1 + l] == c
			&& l == 0 && c == '"')
		|| (str[i + l] == '$' && str[i + 1 + l] == c
			&& l == 0 && c == '\'')))
			l++;
		i++;
	}
	i = 0;
	if (!str)
		return (0);
	dest = 0;
	ft_get_all((void **)&dest, (size - l + 1), 0);
	l = 0;
	while (str[i + l] && i < size)
	{
		if ((str[i + l] == '$' && str[i + 1 + l] == c
			&& l == 0 && c == '"')
		|| (str[i + l] == '$' && str[i + 1 + l] == c
			&& l == 0 && c == '\''))
			l++;
		dest[i] = str[i + l];
		i++;
	}
	dest[i] = 0;
	return (dest);
}

int	ft_separate_env(char *rtn, t_data **data)
{
	size_t	first;
	size_t	i;
	char	c;

	first = 0;
	i = 0;
	c = '\0';
	while (rtn[i])
	{
		while (rtn[i] && ft_space(rtn[i]))
			i++;
		if (!ft_space(rtn[i]))
		{
			ft_get_end(&first, &i, rtn, c);
			if (ft_get_str_env(&rtn[first], data, i - first) == 0)
				return (0);
			if (!rtn[i])
				return (1);
		}
		i++;
	}
	return (1);
}
