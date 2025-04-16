#ifndef EXECUTION_H
# define EXECUTION_H

#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <signal.h>
#include "../envirement/envirement.h"
#include "../parsing/parsing.h"
#include "../parsing/str_pars/str_pars.h"
#include "../built_in/built_in.h"

#define BUFFER_SIZE 1024

/*A struct to split portions of t_data's*/
typedef struct s_data_chunk
{
	t_data				*chunk;
	int					type;
	struct s_data_chunk	*next;
}						t_data_chunk;
typedef struct s_command
{
	char	*name;
	char	**argv;
	char	**env;
	int		in;
	int		out;
	int		to_close;
	int		is_built_in;
}			t_command;
typedef struct s_child_process
{
	int	pid;
	struct s_child_process	*next;
}							t_child_process;
/*A struct to collect data in one spot for easy deallocation*/
typedef	struct s_collector
{
	t_data_chunk	*chunks;
	t_child_process	*child_processes;
	int				here_doc[17];
	char			*tmp_files[17];
}					t_collector;

/*Adds a new chunk to the end of the chunks list*/
int			ft_addchunk(t_data_chunk **chunks, t_data *start, t_data *finish, int type);
void		ft_destroy_chunks(t_data_chunk **chunks);

int			ft_convert_to_chunks(t_data *data, t_data_chunk **chunks);
int			ft_execute_chunks(void);
size_t		ft_cmdlen(t_data *data);

void		ft_set_command_env(t_command *command, char *name, char **argv, char **env);
void		ft_set_command_io(t_command *command, int in, int out, int to_close);
void		ft_clean_command(t_command	command);

int			ft_get_next_line(int fd, char **line);

int			ft_here_doc(char *limitter, int *in, char **tmp, size_t i);

int			ft_openio(int io[2], t_data *data);
int			ft_checkcmd(char	*cmd, char **path, char **result);

t_collector	*ft_get_collector(void);
void		ft_clean_collector(int degree);

int			ft_is_built_in(char *cmd);

int			ft_exit_status(int status);

int			ft_add_new_child(t_child_process **children, int pid);
void		ft_destroychildren(t_child_process **children);

int			ft_isdir(char *dir);

void		ft_free_int();

#endif