#include "envirement.h"

char	*ft_strstr(char *haystack, char *needle, size_t h_size, size_t n_size)
{
	size_t	i;
	size_t	j;

	if (!n_size)
		return (haystack);
	i = 0;
	while (i < h_size && haystack[i])
	{
		j = 0;
		while (i + j < h_size && j < n_size && haystack[i + j] && needle[j] == haystack[i + j])
			j++;
		if (j == n_size || !needle[j])
			return (haystack + i);
		i++;
	}
	return (NULL);
}