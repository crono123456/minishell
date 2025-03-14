#include "envirement.h"

char	**ft_getdata(char *str)
{
	char	**words;
	char	**rtn;

	words = ft_split(str, '=', NULL);
	if (!words)
		return (NULL);
	if (words[1])
		return (words);
	rtn = malloc(sizeof(char *) * 3);
	if (!rtn)
		return (ft_free(words), NULL);
	words[1] = ft_strdup("", 0);
	if (!words[1])
		return (free(rtn), ft_free(words), NULL);
	rtn[0] = words[0];
	rtn[1] = words[1];
	rtn[2] = NULL;
	free(words);
	return (rtn);
}

t_table	*ft_get_envirement(char *v[])
{
	char	**row;
	t_table	*env;
	size_t	i;

	env = NULL;
	i = 0;
	while (v[i])
	{
		row = ft_getdata(v[i]);
		if (!row)
			return (ft_destroytable(env), NULL);
		if (!ft_addrow(&env, row[0], row[1], 2))
			return (ft_free(row), ft_destroytable(env), NULL);
		free(row);
		i++;
	}
	return (env);
}

int	ft_addcopy_to_env(t_table **table, char *key, char *value, int visbility)
{
	t_table	*exist;
	char 	*new_key;
	char	*new_value;

	exist = ft_getrow(*table, key);
	if (!exist)
		new_key = ft_strdup(key, ft_strlen(key, 0));
	else
		new_key = exist->key;
	if (!new_key)
		return (0);
	new_value = ft_strdup(value, ft_strlen(value, 0));
	if (!new_value)
		return (free(new_key), 0);
	if (!ft_addrow(table, new_key, new_value, visbility))
		return (free(new_key), free(new_value), 0);
	return (1);
}

void	ft_itoa(int	nbr, char *out)
{
	int		t;
	size_t	i;
	int		m;

	i = 0;
	m = 100;
	while (nbr)
	{
		t = nbr / m;
		nbr %= m;
		m /= 10;
		out[i] = t + '0';
		if (t > 0)
			i++;
	}
	out[i + 1] = 0;
}

int	ft_isnbr(char *str)
{
	
	if (*str == '-' || *str == '+')
		str++;
	if (!*str)
		return (0);
	while (*str)
	{
		if (*str < '0' || *str > '9')
			return (0);
		str++;
	}
	return (1);
}

long	ft_atol(char *str)
{
	long	t;
	int		s;

	t = 0;
	s = 1;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			s = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		t = t * 10 + *str - '0';
		if (t >= 2147483647)
			return (2147483647 * s);
		str++;
	}
	return (t * s);
}

int	ft_update_shell_lvl(t_table **env)
{
	t_table *slv;
	char	value[4];
	long	nbr;

	value[0] = 0;
	value[1] = 0;
	slv = ft_getrow(*env, "SHLVL");
	if (!slv || !ft_isnbr(slv->value))
		value[0] = '1';
	else if (!value[0])
	{
		nbr = ft_atol(slv->value);
		if (nbr < 0)
			value[0] = '0';
		else if (nbr == 999)
			value[0] = 0;
		else
			ft_itoa(nbr + 1, value);
	}
	if (!ft_addcopy_to_env(env, "SHLVL", value, 2))
		return (0);
	return (1);
}

int	ft_getcurrentdir(t_table **env)
{
	char	dir[PATH_MAX];

	if (getcwd(dir, PATH_MAX) && !ft_addcopy_to_env(env, "PWD", dir, 2))
		return (0);
	return (1);
}

int	ft_get_prompt(t_table **env)
{
	char	*pwd;
	char	*home;
	size_t	size;

	pwd = ft_get_value(*env, "PWD");
	home = ft_get_value(*env, "HOME");
	if (home && !ft_strcmp(pwd, home, ft_strlen(home, 0) + 1))
	{
		if (!ft_addcopy_to_env(env, "PS1", "~", 0))
			return (0);
		return (1);
	}
	size = ft_strlen(pwd, 0);
	while (pwd[size - 1] != '/')
		size--;
	if (!ft_addcopy_to_env(env, "PS1", &pwd[size], 0))
		return (0);
	return (1);
}

int	ft_adddefault(t_table **env, char *name)
{
	t_table	*tmp;

	tmp = ft_getrow(*env, "_");
	if (!tmp && !ft_addcopy_to_env(env, "_", name, 3))
		return (0);
	if (tmp && !ft_addcopy_to_env(env, "_", tmp->value, 3))
		return (0);
	if(!ft_addcopy_to_env(env, "?", "0", 0))
		return (0);
	tmp = ft_getrow(*env, "PATH");
	if (!tmp && !ft_addcopy_to_env(env, "PATH", "/usr/gnu/bin:/usr/local/bin:/bin:/usr/bin:.", 0))
		return (0);
	if (!ft_update_shell_lvl(env))
		return (0);
	tmp = ft_getrow(*env, "PWD");
	if (!tmp && !ft_getcurrentdir(env))
		return (0);
	if (!ft_addrow(env, "OLDPWD", NULL, 1))
		return (0);
	if (!ft_get_prompt(env))
		return (0);
	return (1);
}

void	ft_printenv(t_table *env)
{
	while (env)
	{
		if (env->visibility >= 2)
			printf("%s=%s\n", env->key, env->value);
		env = env->next;
	}
}

void	ft_printexport(t_table *env)
{
	while (env)
	{
		if (env->visibility == 2)
			printf("declare -x %s=\"%s\"\n", env->key, env->value);
		else if (env->visibility == 1)
			printf("declare -x %s\n", env->key);
		env = env->next;
	}
}
