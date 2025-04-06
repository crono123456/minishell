#include "../parsing/str_pars/str_pars.h"
#include <linux/limits.h>

int	ft_pwd(const char *name, char * const *arv, char * const *env)
{
	char	buf[PATH_MAX];
	char	*str;
	size_t	i;

	i = 0;
	(void)name;
	(void)env;
	(void)arv;
	str = getcwd(buf, PATH_MAX);
	if (!str)
		return (-1);
	while (buf[i])
	{
		write(1, &buf[i], 1);
		i++;
	}
	write(1, &buf[i], 1);
	return (1);
}
