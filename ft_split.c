#include "minishell.h"

static int	ft_len(const char *s, int i, char c)
{
	int	len;

	len = 0;
	while (s[i] && s[i] != c)
	{
		i++;
		len++;
	}
	return (len);
}

static int	ft_count(char const *s, char c)
{
	int	i;
	int	k;
	int	j;

	i = 0;
	k = 0;
	j = 0;
	while (s[i])
	{
		if (s[i] != c)
			j = 1;
		if (s[i] == c)
		{
			if (j == 1)
			{
				k++;
				j = 0;
			}
		}
		i++;
	}
	if (j == 1)
		k++;
	return (k);
}

static void	ft_free(char **split, int i)
{
	while (i--)
		free(split[i]);
	free(split);
}

static int	ft_tret(char **split, const char *s, char c, int n)
{
	int		i;
	int		j;
	int		k;
	char	*str;

	i = 0;
	j = 0;
	while (i < n)
	{
		k = 0;
		while (s[j] && s[j] == c)
			j++;
		str = (char *)malloc(ft_len(s, j, c) + 1);
		if (!str)
		{
			ft_free(split, i);
			return (0);
		}
		while (s[j] && s[j] != c)
			str[k++] = s[j++];
		str[k] = '\0';
		split[i++] = str;
	}
	split[i] = 0;
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**split;
	int		x;

	if (!s)
		return (0);
	x = ft_count(s, c);
	split = (char **)malloc((x + 1) * sizeof(char *));
	if (!split)
		return (0);
	if (!ft_tret(split, s, c, x))
		return (0);
	return (split);
}