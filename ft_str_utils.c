#include "minishell.h"

int	ft_count_data(char *str, char c)
{
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] == c)
			j++;
		i++;
	}
	return (j);
}

char	ft_get_char(char *str)
{
	int		i;
	int		j;
	char	*data;

	data = "|><$";
	i = 0;
	while (str[i])
	{
		j = 0;
		while (data[j])
		{
			if (data[j] == str[i])
				return (data[j]);
			j++;
		}
		i++;
	}
	return (0);
}

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while(str[i])
		i++;
	return (i);
}

char	*ft_strdup(char *str, size_t size)
{
	char	*new;
	size_t	i;

	new = malloc(size + 1);
		if (!new)
		return (NULL);
	i = 0;
	while (i < size)
	{
		new[i] = str[i];
		i++;
	}
	new[i] = 0;
	return (new);
}

char	*ft_strjoin(char *s1, char *s2)
{
	char	*new;
	size_t	i;
	size_t	j;
	size_t	sum;

	sum = ft_strlen(s1) + ft_strlen(s2);
	new = malloc(sum + 1);
	if (!new)
		return (NULL);
	i = 0;
	while (i < ft_strlen(s1))
	{
		new[i] = s1[i];
		i++;
	}
	j = 0;
	while (j < ft_strlen(s2))
	{
		new[i + j] = s2[j];
		j++;
	}
	new[i + j] = 0;
	return (new);
}
