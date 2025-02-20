#include "minishell.h"

char	**ft_get_string(char *text, char **dest, int sum)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (text[i])
	{
		if (text[i] == ' ' || text[i] == '	' || (text[i] == '$' && text[i + 1] == '(') || i == 0)
		{
			sum = ft_get_count(&text[i], '\"', i, 0) - 1;
			if (sum < 0)
				break ;
			dest[j] = ft_get_separate(&text[i], '\"', i, 0);
			i += sum;
			j++;
		}
		i++;
	}
	dest[j] = 0;
	return (dest);
}

char	**ft_getN1(char *text, int sum)
{
	int		i;
	int		j;
	char	**dest;

	i = 0;
	j = 0;
	while (text[i])
	{
		if (text[i] == ' ' || text[i] == '	' ||
			(text[i] == '$' && text[i + 1] == '(') || i == 0)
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
	dest = (char **)malloc(sizeof(char *) * (sum + 1));
	if (!dest)
		return (0);
	return (ft_get_string(text, dest, 0));
}
