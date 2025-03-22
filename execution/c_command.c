#include "execution.h"

void	ft_clean_command(t_command	command)
{
	free(command.name);
	free(command.argv);
	ft_free_str(command.env);
}

void	ft_set_command_env(t_command *command, char *name, char **argv, char **env)
{
	command->name = name;
	command->argv = argv;
	command->env = env;
}

void	ft_set_command_io(t_command *command, int in, int out, int to_close)
{
	command->in = in;
	command->out = out;
	command->to_close = to_close;
}