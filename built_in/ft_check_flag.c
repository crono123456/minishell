#include "built_in.h"

int	ft_check_flag(char flag, char **argv, char ***setargv)
{
	char	*current;
	size_t	i;
	int		rtn;

	i = 0;
	rtn = 0;
	while (argv[i])
	{
		current = argv[i];
		if (*current != '-')
			return (*setargv = &argv[i], rtn);
		current++;
		if (!*current)
			return (*setargv = &argv[i], rtn);
		while (*current && *current == flag)
			current++;
		if (*current)
			return (*setargv = &argv[i], rtn);
		rtn = 1;
		i++;
	}
	return (*setargv = &argv[i], rtn);
}
