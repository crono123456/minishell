#ifndef EXECUTION_H
# define EXECUTION_H

#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include "../envirement/envirement.h"
#include "../parsing/parsing.h"

#define BUFFER_SIZE 1024

typedef struct s_data_chunc
{
	t_data				*chunc;
	int					type;
	struct s_data_chunc	*next;
}						t_data_chunc;
typedef struct s_command
{
	char	*name;
	char	**argv;
	char	**env;
	int		in;
	int		out;
	int		to_close;
}			t_command;

int		ft_addchunc(t_data_chunc **chuncs, t_data *start, t_data *finish, int type);

int		ft_convert_to_chuncs(t_data *data, t_data_chunc **chuncs);
int		ft_execute_chuncs(t_data_chunc *chunks, t_table **env);
size_t	ft_cmdlen(t_data *data);

void	ft_set_command_env(t_command *command, char *name, char **argv, char **env);
void	ft_set_command_io(t_command *command, int in, int out, int to_close);
void	ft_clean_command(t_command	command);

int		ft_get_next_line(int fd, char **line);

int		ft_here_doc(char *limitter, int *in, t_table *env, size_t i);

int		ft_openio(int io[2], int hd[17], t_data *data);
int		ft_checkcmd(char	*cmd, char **path, char **result);

#endif