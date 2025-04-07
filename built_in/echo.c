#include "../parsing/str_pars/str_pars.h"
#include "built_in.h"

int	ft_echo(const char *name, char * const *arv, char * const *env)
{
	size_t	i;
	size_t	j;

	i = ft_check_flag('n', arv, &arv);
	j = 0;
	while (arv[j + 1])
	{
		ft_printf(1, "%s ", arv[j]);
		j++;
	}
	ft_printf(1, "%s", arv[j]);
	if (!i)
		write(1, "\n", 1);
	return (0);
}
