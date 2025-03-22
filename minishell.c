#include "minishell.h"

int	ft_execute(t_data *data, t_table **env)
{
	t_data_chunc	*chuncs;

	chuncs = NULL;
	if (!ft_convert_to_chuncs(data, &chuncs))
		return (0);
	ft_execute_chuncs(chuncs, env);
	return (1);
}

int main(int argc, char *argv[], char *arge[])
{
	(void)argc;
	t_table		*env;
	t_data		*data;
	char	*str;
	t_others	*o;

	env = NULL;
	if (!ft_get_envirement(arge, &env) || !ft_adddefault(&env, argv[0]))
		return (ft_destroytable(env), 1);
	o = NULL;
	while (1)
	{
		str = readline(ft_get_value(env, "PS1"));
		if (!str)
			return (write(1, "exit\n", 5), 0);
		add_history(str);
		ft_get_comands(str, &data, &env, &o);
		if (data)
			ft_execute(data, &env);
		free(str);
	}
	
	ft_destroytable(env);
}