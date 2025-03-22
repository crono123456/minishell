#include "envirement.h"

static void	ft_itoa(int nbr, char *out)
{
	int		t;
	size_t	i;
	int		m;

	i = 0;
	m = 100;
	while (nbr)
	{
		t = nbr / m;
		nbr %= m;
		m /= 10;
		out[i] = t + '0';
		if (t > 0)
			i++;
	}
	out[i + 1] = 0;
}

static int	ft_isnbr(char *str)
{
	if (*str == '-' || *str == '+')
		str++;
	if (!*str)
		return (0);
	while (*str)
	{
		if (*str < '0' || *str > '9')
			return (0);
		str++;
	}
	return (1);
}

long	ft_atol(char *str)
{
	long	t;
	int		s;

	t = 0;
	s = 1;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			s = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		t = t * 10 + *str - '0';
		if (t >= 2147483647)
			return (2147483647 * s);
		str++;
	}
	return (t * s);
}

static void	ft_bzero(char *str, size_t size)
{
	size_t	i;

	i = 0;
	while (i < size)
	{
		str[i] = 0;
		i++;
	}
}

int	ft_update_shell_lvl(t_table **env)
{
	t_table	*slv;
	char	value[4];
	long	nbr;

	ft_bzero(value, 4);
	slv = ft_getrow(*env, "SHLVL");
	if (!slv || !ft_isnbr(slv->value))
		value[0] = '1';
	else if (!value[0])
	{
		nbr = ft_atol(slv->value);
		if (nbr < 0 || nbr >= 2147483647)
			value[0] = '0';
		else if (nbr >= 999 && nbr < 2147483647)
		{
			value[0] = '1';
			printf("minishell: warning: shell level (%ld)\
 too high, resetting to 1\n", nbr + 1);
		}
		else
			ft_itoa(nbr + 1, value);
	}
	if (!ft_addcopy_to_env(env, "SHLVL", value, 2))
		return (0);
	return (1);
}
