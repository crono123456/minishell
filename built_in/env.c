#include "built_in.h"

int	ft_env(const char *name, char * const *argv, char * const *env)
{
	size_t	i;

	(void)name;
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
	return (0);
}