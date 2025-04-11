#include "built_in.h"

int	ft_execve_built_in(const char *name, char * const *argv, char * const *env)
{
	int	rtn;

	(void)env;
	rtn = -1;
	if (!ft_strcmp_str((char *)name, "echo", 5))
		rtn = ft_echo((char **)argv);
	else if (!ft_strcmp_str((char *)name, "env", 4))
		rtn = ft_env((char **)argv);
	else if (!ft_strcmp_str((char *)name, "pwd", 4))
		rtn = ft_pwd();
	else if (!ft_strcmp_str((char *)name, "exit", 6))
		rtn = ft_exit((char **)argv);
	else if (!ft_strcmp_str((char *)name, "cd", 3))
		rtn = ft_cd((char **)argv);
	else if (!ft_strcmp_str((char *)name, "export", 7))
		rtn = ft_export((char **)argv);
	else if (!ft_strcmp_str((char *)name, "unset", 6))
		rtn = ft_unset((char **)argv);
	if (rtn != -1)
		(ft_get_all(NULL, 0, 1), ft_destroytable(ft_envirement()), rl_clear_history(), exit(rtn));
	return (rtn);
}
