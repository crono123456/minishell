#include "../parsing/str_pars/str_pars.h"

int	ft_cd(const char *name, char * const *arv, char * const *env)
{
	int		dir;
	char	*ndir;
	t_table	*item;

	item = *ft_envirement();
	if (!arv)
	{
		dir = ft_get_value(item, "HOME");
		if (!dir)
			return (ft_printf(2, "bash: cd: HOME not set"), 1);
		dir = chdir(dir);
	}
	else if (!ft_strcmp_str(arv, "-", ft_strlen(arv)))
	{
		dir = ft_get_value(item, "OLDPWD");
		if (!dir)
			return (ft_printf(2, "bash: cd: HOME not set"), 1);
		dir = chdir(dir);
	}
	else
		dir = chdir(arv);
	if (dir == -1)
		return (ft_printf(2, "cd: no such file or directory:%s", arv), 1);
	return (dir);
}
