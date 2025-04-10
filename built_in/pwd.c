#include "built_in.h"

int	ft_pwd(void)
{
	char	buf[PATH_MAX];

	if (!getcwd(buf, PATH_MAX))
		return (1);
	ft_printf(1, "%s\n", buf);
	return (0);
}
