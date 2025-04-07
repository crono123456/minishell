#include "../parsing/str_pars/str_pars.h"

int	ft_cd(const char *name, char * const *arv, char * const *env)
{
	int		dir;
	t_table	*item;

	item = *ft_envirement();
	if (!arv)
		dir = chdir(ft_get_value(item, "HOME"));
	else if (!ft_strcmp_str(arv, "-", ft_strlen(arv)))
		dir = chdir(ft_get_value(item, "OLDPWD"));
	else
		dir = chdir(arv);
	return (dir);
}
