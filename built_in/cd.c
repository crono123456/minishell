#include "../parsing/str_pars/str_pars.h"

int	ft_cd(const char *name, char * const *arv, char * const *env)
{
	int		dir;
	t_table	*item;

	if (!ft_get_envirement(env) || !ft_adddefault(&item, arv[0]))
        return (1);
	if (!arv)
		dir = chdir(ft_get_value(item, "HOME"));
	else if (!ft_strcmp_str(arv, "-", ft_strlen(arv)))
		dir = chdir(ft_get_value(item, "OLDPWD"));
	else
		dir = chdir(arv);
	return (dir);
}
