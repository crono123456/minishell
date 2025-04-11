#include "built_in.h"

int	ft_unset(char **argv)
{
	size_t	i;

	i = 1;
	while (argv[i])
	{
		ft_removerow(ft_envirement(), argv[i]);
		i++;
	}
	return (0);
}
