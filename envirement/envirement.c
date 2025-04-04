#include "envirement.h"

t_table	**ft_envirement()
{
	static t_table	*env;

	return (&env);
}

int	ft_getcurrentdir()
{
	char	dir[PATH_MAX];

	if (getcwd(dir, PATH_MAX) && !ft_addcopy_to_env("PWD", dir, 2))
		return (0);
	return (1);
}

char	*ft_setup_pso(char *dir)
{
	char	*tmp;

	tmp = ft_strjoin_str("\x1b[32m➜  \x1b[36m", dir, 15, ft_strlen_str(dir, 0));
	if (!tmp)
		return (NULL);
	dir = ft_strjoin_str(tmp, "\x1b[33m✗\x1b[0m ", ft_strlen_str(tmp, 0), 13);
	free(tmp);
	if (!dir)
		return (NULL);
	return (dir);
}

int	ft_get_prompt(t_table *env)
{
	char	*pwd;
	char	*home;
	size_t	size;
	char	*dir;

	pwd = ft_get_value(env, "PWD");
	home = ft_get_value(env, "HOME");
	if (home && !ft_strcmp_str(pwd, home, ft_strlen_str(home, 0) + 1))
	{
		dir = ft_setup_pso("~");
		if (!dir)
			return (0);
		if (!ft_addcopy_to_env("PS1", dir, 0))
			return (free(dir), 0);
		return (free(dir), 1);
	}
	size = ft_strlen_str(pwd, 0);
	while (pwd[size - 1] != '/')
		size--;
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
	if (!ft_get_prompt(*env))
		return (0);
	return (1);
}

void	ft_printenv()
{
	t_table	*env;

	env = *ft_envirement();
	while (env)
	{
		if (env->visibility >= 2)
			printf("%s=%s\n", env->key, env->value);
		env = env->next;
	}
}

void	ft_printexport()
{
	t_table	*env;

	env = *ft_envirement();
	while (env)
	{
		if (env->visibility == 2)
			ft_printf(1, "declare -x %s=\"%s\"\n", env->key, env->value);
		else if (env->visibility == 1)
			ft_printf(1, "declare -x %s\n", env->key);
		env = env->next;
	}
}
