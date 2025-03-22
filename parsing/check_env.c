#include "parsing.h"

int	ft_yes(char *str)
{
	int	i;

	i = 0;
	if (!ft_is_alpha(str[0]))
	{
		while (str[i])
		{
			if (str[i] == '$')
				return (1);
			i++;
		}
	}
	return (0);
}

char	ft_special_chars(char c)
{
	char	*str;
	int		i;

	i = 0;
	str = "+/=.,%^~:};']\\ \"";
	while (str[i])
	{
		if (str[i] == c)
			return (str[i]);
		i++;
	}
	return (0);
}

int	ft_is_alpha(char c)
{
	return (((c >= 'a' && c <= 'z')
			|| (c >= 'A' && c <= 'Z')
			|| c == '_')
	);
}
