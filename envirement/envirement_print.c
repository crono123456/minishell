#include "envirement.h"

void	ft_printenv(void)
{
	t_table	*env;

	env = *ft_envirement();
	while (env)
	{
		if (env->visibility >= 2)
			ft_printf(1, "%s=%s\n", env->key, env->value);
		env = env->next;
	}
}

void	ft_printexport(void)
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
