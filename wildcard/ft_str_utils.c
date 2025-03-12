#include "wildcard.h"

void	ft_strcpy(char *s1, char *s2, size_t size)
{
	size_t	i;

	i = 0;
	if (!s2)
		return (ft_strfill(s1, 0, size));
	while (s2[i] && i < size)
	{
		s1[i] = s2[i];
		i++;
	}
	s1[i] = 0;
}

char	*ft_strdup(char *str, size_t size)
{
	char	*duplicate;

	if (!str)
		return (NULL);
	duplicate = malloc(size + 1);
	if (!duplicate)
		return (NULL);
	ft_strcpy(duplicate, str, size);
	return (duplicate);
}

char	*ft_strjoin(char *s1, char *s2, size_t s1_size, size_t s2_size)
{
	char	*joined;

	if (!s1 && !s2)
		return (NULL);
	else if (!s1)
		return (ft_strdup(s2, s2_size));
	else if (!s2)
		return (ft_strdup(s1, s1_size));
	joined = malloc(s1_size + s2_size + 1);
	if (!joined)
		return (NULL);
	ft_strcpy(joined, s1, s1_size);
	ft_strcpy(joined + s1_size, s2, s2_size);
	return (joined);
}

char	*ft_strstr(char *haystack, char *needle, size_t h_size, size_t n_size)
{
	size_t	i;
	size_t	j;

	i = 0;
	if (!n_size)
		return (haystack);
	while (i < h_size && haystack[i])
	{
		j = 0;
		while (i + j < h_size && haystack[i + j]
			&& j < n_size && needle[j] == haystack[i + j])
			j++;
		if (j == n_size || !needle[j])
			return (haystack + i);
		i++;
	}
	return (NULL);
}

char	*ft_mix(char *s1, char *s2)
{
	char	*tmp;
	char	*result;

	tmp = NULL;
	if (s1)
	{
		tmp = ft_strjoin(s1, " ", ft_strlen(s1, 0), 1);
		if (!tmp)
			return (NULL);
	}
	result = ft_strjoin(tmp, s2, ft_strlen(tmp, 0), ft_strlen(s2, 0));
	free(tmp);
	if (!result)
		return (NULL);
	return (result);
}
