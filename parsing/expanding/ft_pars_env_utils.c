#include "expanding.h"

int	ft_get_size_result(char *text, t_others **others)
{
	int	j;

	j = 0;
	if (text[0] == '(' || text[0] == ')')
		return (-1);
	while (text[j] && ft_is_alpha(text[j]))
	{
		j++;
		((*others)->init)->i++;
	}
	return (j);
}

static int	get_str_no_qout(char *str, char **dest, size_t *l, size_t size)
{
	size_t	i;
	char	c;
	int		n;

	i = 0;
	n = 0;
	c = ft_get_qout(str[i++]);
	while (str[i] && i < size)
	{
		if (str[i] == '(')
			n++;
		else if ((str[i] == c && n == 0) || !str[i])
		{
			if (str[i])
				i++;
			break ;
		}
		else if (n != 0 && str[i] == ')')
			n--;
		else
			(*dest)[(*l)++] = str[i];
		i++;
	}
	return (i);
}

static void	ft_remove_qoutes(char *str, size_t size, char **dest, size_t i)
{
	size_t	l;
	char	c;

	l = 0;
	c = 0;
	while (str[i] && i < size)
	{
		c = ft_get_qout(str[i]);
		if (c != 0)
		{
			i += get_str_no_qout(&str[i], dest, &l, size);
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

char	*ft_strdup_str_env(char *str, size_t size, size_t i, int l)
{
	char	c;
	char	*dest;

	c = 0;
	while (str[i + l] && i + l < size)
	{
		c = ft_get_qout(str[i + l]);
		if (c != 0)
		{
			if (c == str[i + l])
				l++;
			while (str[i + l] && str[i + l] != c)
				i++;
			if (str[i + l] == c)
				l++;
			c = 0;
		}
		else
			i++;
	}
	if (!ft_get_all((void **)&dest, ((ft_strlen(str) - l) + 1), 0))
		return (0);
	ft_remove_qoutes(str, size, &dest, 0);
	return (dest);
}

int	ft_get_str_env(char	*rtn, t_data **data, size_t n, t_others **others)
{
	char	*str;
	char	*string;
	t_data	*new;

	str = ft_strdup(rtn, n);
	if (ft_is_it_in(str, '*'))
	{
		if (!ft_is_it_in(str, '\'') && !ft_is_it_in(str, '"') && !ft_is_it_in(str, '$'))
		{
			ft_get_wildcard(0, str, &string);
			if (string != 0)
				return (ft_separate_env(string, data, others, 0));
		}
	}
	// str = ft_strdup_str_env(rtn, n, 0, 0);
	if (!str)
		return (0);
	if (!ft_strcmp_str(str, "~", ft_strlen(str)))
		str = ft_get_value((*others)->item, "HOME");
	new = ft_new_list(str, (*others)->type);
	if (!new)
		return (0);
	(*others)->type = 0;
	ft_add_list_back(data, new);
	return (1);
}
