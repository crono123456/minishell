#include "envirement.h"

int	ft_strcmp(char *s1, char *s2, size_t size)
{
	size_t	i;

	i = 0;
	while (s1[i] && i < size && s1[i] == s2[i])
		i++;
	if (i == size)
		return (0);
	return (s1[i] - s2[i]);
}

char	*ft_strchar(char *str, int c)
{
	while (*str)
	{
		if (*str == (char)c)
			return (str);
		str++;
	}
	return (NULL);
}

size_t	ft_strlen(char *str, int c)
{
	size_t	i;

	i = 0;
	while (str[i] && str[i] != (char)c)
		i++;
	return (i);
}

char	*ft_strdup(char *str, size_t size)
{
	char	*dup;
	size_t	i;

	dup = malloc(size + 1);
	if (!dup)
		return (NULL);
	i = 0;
	while (i < size)
	{
		dup[i] = str[i];
		i++;
	}
	return (dup[i] = 0, dup);
}

char	*ft_strjoin(char *s1, char *s2, size_t s2_size)
{
	char	*join;
	size_t	i;
	size_t	j;

	if (!s1)
		return (ft_strdup(s2, s2_size));
	join = malloc(ft_strlen(s1, 0) + s2_size + 1);
	if (!join)
		return (NULL);
	i = 0;
	while (s1[i])
	{
		join[i] = s1[i];
		i++;
	}
	j = 0;
	while (j < s2_size)
	{
		join[i + j] = s2[j];
		j++;
	}
	return (join[i + j] = 0, join);
}
