#include "built_in.h"

static void	ft_get_return(int *dir, char **pwd, char *arv)
{
	if (*dir == -1)
		return (ft_printf(2, "cd: no such file or directory:%s", arv), 1);
	if (!ft_addcopy_to_env("OLDPWD", ft_get_value(*ft_envirement(), "PWD"), 2))
		return (0);
	if (!getcwd(*pwd, PATH_MAX))
		return (0);
	if (!ft_addcopy_to_env("PWD", *pwd, 2))
		return (0);
}

int	ft_cd(const char *name, char * const *arv, char * const *env)
{
	int		dir;
	char	*ndir;
	char	pwd[PATH_MAX];
	t_table	*item;

	item = *ft_envirement();
	if (!arv[1])
	{
		ndir = ft_get_value(item, "HOME");
		if (!ndir)
			return (ft_printf(2, "bash: cd: HOME not set"), 1);
		dir = chdir(ndir);
	}
	else if (!ft_strcmp_str(arv[1], "-", ft_strlen(arv[1])))
	{
		ndir = ft_get_value(item, "OLDPWD");
		if (!ndir)
			return (ft_printf(2, "bash: cd: OLDPWD not set"), 1);
		dir = chdir(ndir);
	}
	else
		dir = chdir(arv[1]);
	ft_get_return(&dir, &pwd, arv);
	return (1);
}
