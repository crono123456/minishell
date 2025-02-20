#include "minishell.h"

int	ft_executecmd(char	*argv[], char *env[])
{
	int	pid;

	pid = fork();
	if (pid == -1)
	{
		printf("\e[31mError\e[0m\nfailed to create a child process\n");
		return (0);
	}
	if (pid == 0)
	{
		if (execve(argv[0], argv, env) == -1)
			(printf("minishell: %s: commad not found\n", argv[0]), exit(1));
	}
	wait(NULL);
	return (1);
}
