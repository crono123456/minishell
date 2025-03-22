#include "parsing.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	if (!str || str[0] == '\0')
		return (0);
	while (str[i])
		i++;
	return (i);
}

int	ft_strdup_env(char *str, size_t size, size_t i, char **dest)
{
	int		j;

	j = 0;
	if (!str)
		return (0);
	ft_get_all((void **)dest, (size + 1), 0);
	while (str[i + j] && i < size && str[i + j] != '}')
	{
		if (!ft_is_alpha(str[i + j]))
			break ;
		(*dest)[i] = str[i + j];
		i++;
	}
	(*dest)[i] = 0;
	return (1);
}

char	*ft_strdup(char *str, size_t size)
{
	char	*dest;
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	dest = 0;
	ft_get_all((void **)&dest, (size + 1), 0);
	while (str[i] && i < size)
	{
		dest[i] = str[i];
		i++;
	}
	dest[i] = 0;
	return (dest);
}
