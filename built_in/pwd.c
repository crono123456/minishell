#include "built_in.h"

int	ft_pwd(void)
{
	char	buf[PATH_MAX];
	char	*a;

	if (!getcwd(buf, PATH_MAX))
		return (1);
	a = buf;
	ft_printf(1, "%s\n", &a);
	return (0);
}
