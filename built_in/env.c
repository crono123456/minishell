#include "built_in.h"

int	ft_env(char **argv)
{
	if (argv[1])
		return (ft_printf(2, "%s: too many options\n", argv[0]), 127);
	ft_printenv();
	return (0);
}
