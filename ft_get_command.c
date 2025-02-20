#include "minishell.h"

char	*ft_get_fill_athers(char *str, int j)
{
	int		l;
	int		i;
	char	*dest;

	l = 0;
	if (j > 0)
	{
		i = 0;
		dest = malloc(ft_strlen(str) - j + 1);
		if (!dest)
			return (0);
		while (str[i + l])
		{
			dest[l] = str[i + l];
			if(str[i + l] == '(')
				i += j;
			l++;
		}
		dest[l] = 0;
	}
	else
		dest = ft_strdup(str, ft_strlen(str));
	return (dest);
}

void	ft_get_fill(char *text, t_data **data, int sum)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (text[i])
	{
		if (text[i] == ' ' || text[i] == '	' ||
			(text[i] == '$' && text[i + 1] == '(') || i == 0)
		{
			sum = ft_get_count(&text[i], '\"', i, 0) - 1;
			if (sum < 0)
				break ;
			(*data)->para[j] = ft_get_separate(&text[i], '\"', i, 0);
			i += sum;
			j++;
		}
		i++;
	}
	(*data)->para[j] = 0;
}

int	ft_get_numqout(char *str, int i, char c, int k)
{
	int	j;
	int	pos;
	int	count;

	j = 0;
	count = 0;
	pos = 0;
	if (c == ')')
		pos = 1;
	while (j < i && str[j])
	{
		if (str[j] == '\"' && c != '\"' && pos == 0 && k == 0)
			c = '\"';
		else if (str[j] == '\'' && c != '\'' && pos == 0 && k == 0)
			c = '\'';
		if (str[j] == c)
		{
			pos++;
			if (c == ')')
				return (pos % 2);
		}
		j++;
	}
	if (pos == 0)
		return (1337);
	return (pos % 2);
}

char	*ft_get_separate(char *str, char c, int num, int j)
{
	int		start;
	int		end;
	char	*dest;

	while (str[j] == ' ')
		j++;
	start = j;
	if (str[j] == '$')
		c = ')';
	while (str[j])
	{
		if (str[j] == ' ' && (!ft_get_numqout(str, j, c, 0)
			|| ft_get_numqout(str, j, c, 0) == 1337))
			break ;
		if (str[j] == '$')
			c = ')';
		j++;
	}
	end = j;
	if (num != 0)
		end -= 1;
	dest = ft_strdup(&str[start], end);//////// free dest;
	if (!dest)
		return (0);
	return (dest);
}

int	ft_get_count(char *str, char c, int num, int j)
{
	int 		i;
	int 		n;

	i = 0;
	n = 1;
	while (str[j] == ' ')
		j++;
	if (!str[j])
		return (-3);
	if (str[j] == '$')
		c = ')';
	while (str[j])
	{
		if (str[j] == ' ' && (!ft_get_numqout(str, j, c, 0)
			|| ft_get_numqout(str, j, c, 0) == 1337))
			break ;
		if (str[j] == '$')
			c = ')';
		j++;
	}
	if ((num == 0 && j <= 1))
		n = 0;
	while (str[j + i] == ' ' && num != 0)
		i++;
	return (j + i - n);
}

int	ft_get(char *text, t_data **data, int sum)
{
	int		i;
	int		j;
	char	*dest;

	i = 0;
	j = 0;
	while (text[i])
	{
		if (text[i] == ' ' || text[i] == '	' || (text[i] == '$' && text[i + 1] == '(') || i == 0)
		{
			j = ft_get_count(&text[i], '\"', i, 0);
			if (j == -1)
				return (0);
			if (j < 0)
				break ;
			sum += 1;
			i += j - 1;
		}
		i++;
	}
	(*data)->para = (char **)malloc(sizeof(char *) * (sum + 1));
	if (!(*data)->para)
		return (0);
	return (ft_get_fill(text, data, 0), 1);
}

char	*ft_get_space(char *str, t_data **data, t_athers **athers)
{
	int		j;
	int		i;
	int		l;
	char	*dest;

	i = 0;
	j = 0;
	l = 0;
	while(str[i])
	{
		if (str[i] == '\'' && l == 0)
			l = 1;
		if (str[i] == '$' && str[i + 1] == '(' && l == 0)
		{
			i += 2;
			while (str[i + j] && str[i + j] != ')')
				j++;
			(*data)->ather = ft_add_list_back(athers, ft_new_list(ft_getN1(ft_strdup(&str[i], j), 0)));
			i += j + 1;
		}
		i++;
	}
	dest = ft_get_fill_athers(str, j);
	return (free(str), dest);
}

char	*ft_get_command(char *str, t_data **data)
{
	int			i;
	int			j;
	char		*dest;
	t_athers	*athers;

	i = 0;
	j = 0;
	if (!ft_get(str, data, 0))
		return (0);
	while ((*data)->para[i])
	{
		(*data)->para[i] = ft_get_space((*data)->para[i], data, &athers);
		printf("\n");
		// printf("%s\n", (*data)->ather->para[]);
		printf("[[[%s]]]\n", (*data)->para[i]);
		// free((*data)->para[i]);
		i++;
	}
	i = 0;
	// if (!((*data)->ather))
	// 	return (0);
	// while ((*data)->ather->para[i])
	// {
	// 	printf("[[[[%s]]]]\n", (*data)->ather->para[i]);
	// 	i++;
	// }
	return (str);
}
