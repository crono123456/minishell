#include "parsing.h"

int	ft_get_p(char *text, char c, int position, int i)
{
	int		count;
	int		n;

	count = 0;
	n = 0;
	while (text[i])
	{
		if (count % 2 != 0 && ft_space(text[i]))
			break ;
		if (text[i] == '(')
			n++;
		if (text[i] == c && n == 0)
		{
			count++;
			if (count == 1)
				position = i;
			return (position);
		}
		if (n != 0 && text[i] == ')')
			n--;
		i++;
	}
	if (count % 2 == 0)
		return (-1);
	return (position);
}

int	ft_get_position(char *text, char c, int position, int i)
{
	int		count;

	count = 0;
	if (c == ')')
		return (ft_get_p(text, c, position, i));
	while (text[i])
	{
		if (count % 2 != 0 && ft_space(text[i]))
			break ;
		if (text[i] == c)
		{
			count++;
			if (count == 1)
				position = i;
			return (position);
		}
		i++;
	}
	if (count % 2 == 0)
		return (-1);
	return (position);
}

int	ft_from_env(t_data **data, t_others **others, char *str, t_data **new)
{
	int		n;
	char	*rtn;

	rtn = 0;
	n = ft_get_env(str, others, &rtn);
	if (ft_space_in(rtn, 0, 0))
	{
		(*others)->first = -1;
		return (ft_separate_env(rtn, data));
	}
	if (n == 0)
		return (0);
	else if (n == -1)
		return (ft_get_all(0, 0, 1), -1);
	*new = ft_new_list(rtn, (*others)->type);
	return (2);
}

int	ft_get_string(t_data **data, char *text, t_others **others)
{
	char	*str;
	int		n;
	t_data	*new;
	
	str = ft_strdup_pars(&text[(*others)->first],
			(*others)->i - (*others)->first, 0, (*others)->c);
	if (!str)
		return (0);
	if (ft_is_it_in(str, '$'))
	{
		n = ft_from_env(data, others, str, &new);
		if (n != 2)
			return (n);
	}
	else
		new = ft_new_list(str, (*others)->type);
	(*others)->type = 0;
	if (!new)
		return (0);
	ft_add_list_back(data, new);
	(*others)->first = -1;
	return (1);
}

char	*ft_strjoin_pars(char **s1, char *s2, int i, int j)
{
	char	*dest;

	if (!*s1 && !s2)
		return (ft_strdup("", 1));
	else if (!*s1 && s2)
		return (ft_strdup(s2, ft_strlen(s2)));
	else if (*s1 && !s2)
		return (ft_strdup(*s1, ft_strlen(*s1)));
	ft_get_all((void **)&dest, (ft_strlen(*s1) + ft_strlen(s2) + 1), 0);
	while ((*s1)[i])
	{
		dest[i] = (*s1)[i];
		i++;
	}
	while (s2[j])
		dest[i++] = s2[j++];
	dest[i] = '\0';
	return (dest);
}

char	*ft_join_with_char(char *s1, char c)
{
	char	*dest;
	int		i;

	i = 0;
	ft_get_all((void **)&dest, (ft_strlen(s1) + 2), 0);
	while (s1[i])
	{
		dest[i] = s1[i];
		i++;
	}
	dest[i++] = c;
	dest[i] = '\0';
	return (dest);
}

char	*ft_strjoin(char *s1, char *s2, int i, int j)
{
	char	*dest;

	if (!s1 && !s2)
		return (ft_strdup("", 0));
	if (!s1 && s2)
		return (ft_strdup(s2, ft_strlen(s2)));
	if (s1 && !s2)
		return (ft_strdup(s1, ft_strlen(s1)));
	ft_get_all((void **)&dest, (ft_strlen(s1) + ft_strlen(s2) + 1), 0);
	while (s1[i])
	{
		dest[i] = s1[i];
		i++;
	}
	while (s2[j])
	{
		dest[i] = s2[j];
		i++;
		j++;
	}
	dest[i] = '\0';
	return (dest);
}
