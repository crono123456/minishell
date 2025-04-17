#include "built_in.h"

int	ft_exit(char **argv, int in_child)
{
	long			i;
	unsigned char	r;

	if (!in_child)
		ft_printf(2, "exit\n", NULL);
	if (!argv[1])
		(ft_get_all(NULL, 0, 1), ft_destroytable(ft_envirement()),
			rl_clear_history(), exit(0));
	if (!ft_isnbr(argv[1]))
		(ft_printf(2,
				"minishell: exit: %s: numeric argument required\n", &argv[1]),
			ft_get_all(NULL, 0, 1), ft_destroytable(ft_envirement()),
			rl_clear_history(), exit(2));
	if (argv[2])
		return (ft_printf(2, "minishell: exit: too many arguments\n", NULL), 1);
	i = ft_atol(argv[1]);
	(ft_get_all(NULL, 0, 1),
		ft_destroytable(ft_envirement()), rl_clear_history());
	if (i > 255)
		exit(0);
	r = i;
	return (exit((int)r), 1);
}
