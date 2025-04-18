#include "built_in.h"

int	ft_exit(char **argv, int in_child)
{
	long			i;

	if (!in_child)
		ft_printf(2, "exit\n", NULL);
	if (!argv[1])
		(ft_get_all(NULL, 0, 1),
			rl_clear_history(),
			ft_stol_ptr(ft_get_value(*ft_envirement(), "?"), &i),
			ft_destroytable(ft_envirement()), exit(i % 255));
	if (!ft_isnbr(argv[1]) || !ft_stol_ptr(argv[1], &i))
		(ft_printf(2,
				"minishell: exit: %s: numeric argument required\n", &argv[1]),
			ft_get_all(NULL, 0, 1), ft_destroytable(ft_envirement()),
			rl_clear_history(), exit(2));
	if (argv[2])
		return (ft_printf(2, "minishell: exit: too many arguments\n", NULL), 1);
	(ft_get_all(NULL, 0, 1),
		ft_destroytable(ft_envirement()), rl_clear_history());
	return (exit(i % 255), 1);
}
