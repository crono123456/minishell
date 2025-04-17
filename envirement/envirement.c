#include "envirement.h"

t_table	**ft_envirement(void)
{
	static t_table	*env;

	return (&env);
}

int	ft_getcurrentdir(void)
{
	char	dir[PATH_MAX];

	if (!getcwd(dir, PATH_MAX))
		return (0);
	if (!ft_addcopy_to_env("PWD", dir, 2))
		return (0);
	return (1);
}

char	*ft_setup_pso(char *dir)
{
	char	*tmp;
	char	*home;
	size_t	size;

	home = ft_get_value(*ft_envirement(), "HOME");
	if (home)
	{
		size = ft_strlen_str(home, 0);
		if (size != 1)
		{
			while (home[size - 1] != '/')
				size--;
		}
		else
			size = 0;
		if (!ft_strcmp_str(dir, &home[size], ft_strlen_str(home, 0) + 1))
			dir = "~";
	}
	tmp = ft_strjoin_str("\001\x1b[32m\002➜  \001\x1b[36;1m\002", dir, 21, ft_strlen_str(dir, 0));
	if (!tmp)
		return (NULL);
	dir = ft_strjoin_str(tmp, "\001\x1b[33m\002✗\001\x1b[0m\002 ", ft_strlen_str(tmp, 0), 17);
	free(tmp);
	if (!dir)
		return (NULL);
	return (dir);
}

int	ft_get_prompt(void)
{
	char	*pwd;
	size_t	size;
	char	*dir;

	pwd = ft_get_value(*ft_envirement(), "PWD");
	size = ft_strlen_str(pwd, 0);
	if (size != 1)
	{
		while (pwd[size - 1] != '/')
			size--;
	}
	else
		size = 0;
	dir = ft_setup_pso(&pwd[size]);
	if (!dir)
		return (0);
	if (!ft_addcopy_to_env("PS1", dir, 0))
		return (free(dir), 0);
	return (free(dir), 1);
}

int	ft_adddefault(t_table **env, char *name)
{
	t_table	*tmp;

	tmp = ft_getrow(*env, "_");
	if (!tmp && !ft_addcopy_to_env("_", name, 3))
		return (0);
	if (tmp && !ft_addcopy_to_env("_", tmp->value, 3))
		return (0);
	if (!ft_addcopy_to_env("?", "0", 0))
		return (0);
	tmp = ft_getrow(*env, "PATH");
	if (!tmp && !ft_addcopy_to_env("PATH",
			"/usr/local/bin:/usr/local/sbin:\
/usr/bin:/usr/sbin:/bin:/sbin:.", 0))
		return (0);
	if (!ft_update_shell_lvl(env))
		return (0);
	tmp = ft_getrow(*env, "PWD");
	if (!tmp && !ft_getcurrentdir())
		return (0);
	if (!ft_addcopy_to_env("OLDPWD", "", 1))
		return (0);
	if (!ft_get_prompt())
		return (0);
	return (1);
}
