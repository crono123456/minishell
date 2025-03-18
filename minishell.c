#include "minishell.h"

int main(int argc, char *argv[], char *arge[])
{
	(void)argc;
	t_table	*env;

	env = NULL;
	if (!ft_get_envirement(arge, &env) || !ft_adddefault(&env, argv[0]))
		return (ft_destroytable(env), 1);
	ft_printexport(env);
	ft_destroytable(env);
}