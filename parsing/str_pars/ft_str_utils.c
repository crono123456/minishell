#include "str_pars.h"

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
	if (!ft_get_all((void **)dest, (size + 1), 0))
		return (0);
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
	if (!ft_get_all((void **)&dest, (size + 1), 0))
		return (0);
	while (str[i] && i < size)
	{
		dest[i] = str[i];
		i++;
	}
	dest[i] = 0;
	return (dest);
}

int	ft_get_string(t_data **data, char *text, t_others **others)
{
	char	*str;

	str = ft_strdup_e(&text[(*others)->first],
			(*others)->i - (*others)->first, (*others)->c, 0);
	if (!str)
		return (0);
	if (ft_separate_env(str, data, others, 0) == 0)
		return (0);
	(*others)->first = -1;
	return (1);
}
