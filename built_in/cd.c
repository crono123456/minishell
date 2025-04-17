#include "built_in.h"

static int	ft_get_return(int dir, char *pwd, char *arv)
{
	t_table	*row;
	char	*tmp;

	if (dir == -1)
		return (ft_printf(2, "cd: no such file or directory: %s\n", &arv), 1);
	tmp = ft_get_value(*ft_envirement(), "PWD");
	if (!tmp)
		tmp = "";
	if (!ft_addcopy_to_env("OLDPWD", tmp, 2))
		return (0);
	if (!getcwd(pwd, PATH_MAX))
		return (0);
	if (!ft_addcopy_to_env("PWD", pwd, 2))
		return (0);
	row = ft_getrow(*ft_envirement(), "PS1");
	if (!row || row->visibility == 2)
		return (1);
	if (!ft_get_prompt())
		return (0);
	return (1);
}

int	ft_cd(char **arv)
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
			return (ft_printf(2, "bash: cd: HOME not set\n", NULL), 1);
	}
	else if (!ft_strcmp_str(arv[1], "-", 2))
	{
		ndir = ft_get_value(item, "OLDPWD");
		if (!ndir)
			return (ft_printf(2, "bash: cd: OLDPWD not set\n", NULL), 1);
		ft_printf(1, "%s\n", &ndir);
	}
	else
		ndir = arv[1];
	dir = chdir(ndir);
	if (ft_get_return(dir, pwd, arv[1]))
		return (0);
	return (1);
}
