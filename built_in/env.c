#include "bulit_in.h"

void	ft_get_envirement(char *argv[], char *env[])
{
	size_t	i;
	if (!argv[1])
	{
		i = 0;
		while (env[i])
		{
			printf("%s\n", env[i]);
			i++;
		}
		exit(0);
	}
	exit(1);
}