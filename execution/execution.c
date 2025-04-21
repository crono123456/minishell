#include "execution.h"

extern int	g_trigger;

void	ft_free_int(int delete_hd)
{
	t_collector	*c;
	int			*hd_fd;
	char		**hd_tmp;
	size_t		i;
	
	c = ft_get_collector();
	hd_fd = c->here_doc;
	hd_tmp = c->tmp_files;
	i = 0;
	while (hd_fd[i] != -1)
	{
		if (hd_fd[i] >= 0)
			close(hd_fd[i]);
		hd_fd[i] = -1;
		if (delete_hd)
			unlink(hd_tmp[i]);
		free(hd_tmp[i]);
		hd_tmp[i] = NULL;
		i++;
	}
}

size_t	ft_cmdlen(t_data *data)
{
	size_t	i;

	i = 0;
	while (data && data->type != 7)
	{
		if (data->type == 0 && data->content)
			i++;
		data = data->next;
	}
	return (i);
}

int	ft_get_argv(t_data **data, char ***argv)
{
	size_t	size;
	size_t	i;

	size = ft_cmdlen(*data);
	if (!size)
		*argv = NULL;
	else
	{
		*argv = malloc((size + 1) * sizeof(char *));
		if (!*argv)
			return (0);
	}
	i = 0;
	while ((*data) && (*data)->type != 7)
	{
		if (size && (*data)->type == 0 && (*data)->content)
		{
			(*argv)[i] = (*data)->content;
			i++;
		}
		(*data) = (*data)->next;
	}
	if (size)
		(*argv)[i] = NULL;
	return (1);
}

size_t	ft_charlistlen(char **list)
{
	size_t	i;

	i = 0;
	while (list[i])
		i++;
	return (i);
}

int	ft_get_to_pipe(t_command *command, t_data **data, char	*p, char **env)
{
	char	**argv;
	char	*name;
	char	**path;

	if (!ft_get_argv(data, &argv))
		return (0);
	if (argv && ft_get_collector()->get_us && !ft_addcopy_to_env("_", argv[ft_charlistlen(argv) - 1], 3))
		return (ft_free_str(argv), 0);
	path = NULL;
	if (argv)
	{
		if (!p)
			p = ".";
		path = ft_split_str(p, ':', "/");
		if (!path)
			return (free(argv), 1);
	}
	name = NULL;
	if (argv && !ft_checkcmd(argv[0], path, &name))
		return (ft_free_str(path), free(argv), 0);
	ft_free_str(path);
	ft_set_command_env(command, name, argv, env);
	return (1);
}

int	ft_same_file(int fd1, int fd2) {
	struct stat	stat1;
	struct stat	stat2;
	if(fstat(fd1, &stat1) < 0)
		return -1;
	if(fstat(fd2, &stat2) < 0)
		return -1;
	return (stat1.st_dev == stat2.st_dev) && (stat1.st_ino == stat2.st_ino);
}

int	ft_redirect(int new_fd, int og_fd)
{
	int	check;

	if (new_fd < 0)
		return (1);
	check = ft_same_file(new_fd, og_fd);
	if (check == -1)
		return (0);
	else if (check)
		return (1);
	if (dup2(new_fd, og_fd) == -1)
		return (0);
	close(new_fd);
	return (1);
}

int	ft_execute_cmd(t_command command, int (*exec)(const char *, char * const *, char * const *))
{
	if (command.to_close >= 0)
		close(command.to_close);
	if (command.in == -1 || command.out == -1)
		return (close(command.in), close(command.out), ft_clean_command(command), 1);
	if (!ft_redirect(command.in, 0) || !ft_redirect(command.out, 1))
		return (close(command.in), close(command.out), ft_clean_command(command), 1);
	if (!command.argv)
		return (ft_clean_command(command), 0);
	if (!command.name)
		return (g_trigger);
	if (exec(command.name, command.argv, command.env) == -1)
		return (ft_clean_command(command), g_trigger);
	return (1);
}

int	ft_execute_in_child(t_command command)
{
	int	pid;
	int	status;
	int (*exec)(const char *, char * const *, char * const *);

	pid = fork();
	if (pid == -1)
		return (0);
	if (pid == 0)
	{
		exec = execve;
		if (command.is_built_in)
			exec = ft_execve_built_in_child;
		status = ft_execute_cmd(command, exec);
		ft_get_all(NULL, 0, 1), ft_clean_collector(3);
		exit(status);
	}
	if (command.in >= 0)
		close(command.in);
	if (command.out >= 0)
		close(command.out);
	free(command.name);
	free(command.argv);
	if (!ft_add_new_child(&ft_get_collector()->child_processes, pid))
		return (0);
	return (1);
}

void	ft_init_fd(int fd[2])
{
	fd[0] = -2;
	fd[1] = -2;
}

size_t	ft_herdoclen(t_data *data)
{
	size_t	i;

	i = 0;
	while (data)
	{
		if (data->type == 4)
			i++;
		data = data->next;
	}
	return (i);
}

int	ft_open_herdocs(t_data *data)
{
	size_t	i;
	int		*hd;
	char	**hd_name;
	int		result;

	i = 0;
	hd = ft_get_collector()->here_doc;
	hd_name = ft_get_collector()->tmp_files;
	while (data)
	{
		if (data->type == 4)
		{
			hd[i + 1] = -1;
			hd_name[i + 1] = NULL;
			result = ft_here_doc(data->content, &hd[i], &hd_name[i], i);
			if (!result)
				return (ft_free_int(1), 0);
			if (result == 130)
				return (ft_free_int(1), ft_addcopy_to_env("?", "130", 0) * 2);
			i++;
		}
		data = data->next;
	}
	return (hd[i] = -1, 1);
}

int	ft_dupio(int io[2])
{
	io[0] = dup(0);
	if (io[0] == -1)
		return (0);
	io[1] = dup(1);
	if (io[1] == -1)
		return (close(io[0]), 0);
	return (1);
}

int	ft_get_backup(int og_io[2])
{
	og_io[0] = dup(0);
	if (og_io[0] == -1)
		return (0);
	og_io[1] = dup(1);
	if (og_io[1] == -1)
		return (close(og_io[0]), 0);
	return (1);
}

int	ft_reset_io(int og_io[2])
{
	if (dup2(og_io[0], 0) == -1)
		return (close(og_io[0]), close(og_io[1]), 0);
	close(og_io[0]);
	if (dup2(og_io[1], 1) == -1)
		return (close(og_io[1]), 0);
	return (close(og_io[1]), 1);
}

int	ft_execute_b(t_data **data, int integers[2][2], char *envc[])
{
	t_command	command;
	int			*io;
	int			*og_io;
	int			exit_status;

	og_io = integers[1];
	io = integers[0];
	if (!ft_openio(io, *data))
			return (0);
	if (!ft_get_to_pipe(&command, data, ft_get_value(*ft_envirement(), "PATH"), envc))
		return (0);
	ft_set_command_io(&command, io[0], io[1], -1);
	if (!ft_get_backup(og_io))
		return (0);
	if (!ft_redirect(io[0], 0) || !ft_redirect(io[1], 1))
		return (close(io[0]), close(io[1]), 0);
	exit_status = ft_execute_built_in(command.name, command.argv, 0);
	free(command.name), free(command.argv);
	if (!ft_reset_io(og_io))
		return (0);
	if (exit_status == -1)
		return (0);
	if (!ft_exit_status(exit_status))
		return (0);
	return (1);
}

int	ft_execute_a(t_data **data, int integers[2][2], char *envc[])
{
	t_command	command;
	int			*io;
	int			*p;

	io = integers[0];
	p = integers[1];
	if (!ft_openio(io, *data))
			return (0);
	if (io[0] == -1)
		return (-1);
	if (!ft_get_to_pipe(&command, data, ft_get_value(*ft_envirement(), "PATH"), envc))
		return (0);
	if ((*data) && (*data)->type == 7)
	{
		if (pipe(p) == -1)
			return (0);
		(*data) = (*data)->next;
	}
	if (io[1] == -2 && p[1] != -2)
		io[1] = p[1];
	ft_set_command_io(&command, io[0], io[1], p[0]);
	if (!ft_execute_in_child(command))
		return (0);
	if (p[0] != -2)
		io[0] = p[0];
	return (ft_init_fd(p), io[1] = -2, 1);
}

int	ft_choose_method(t_data *data)
{
	char	*first;

	first = NULL;
	while (data)
	{
		if (data->type == 7)
			return (0);
		else if (!first && data->type == 0 && (!ft_is_built_in(data->content) || (data->content && (data->content)[0] == '(')) )
			return (0);
		else if (!first && data->type == 0)
			first = data->content;
		data = data->next;
	}
	if (!first)
		return (0);
	return (1);
}

int	ft_get_exit(void)
{
	t_child_process	*child;
	int				status;
	int				exit_status;
	int				received;
	
	received = 0;
	child = ft_get_collector()->child_processes;
	while (child)
	{
		g_trigger = -1;
		if (waitpid(child->pid, &status, 0) == -1)
			break;
		if (!received && WIFSIGNALED(status) && g_trigger != -1)
			(write(2, "\n", 1), received = 1, exit_status = g_trigger);
		else
			exit_status = WEXITSTATUS(status);
		child = child->next;
	}
	ft_clean_collector(2);
	if (!ft_exit_status(exit_status))
		return (0);
	return (1);
}

int	ft_has_pipe(t_data *data)
{
	while (data)
	{
		if (data->type == 7)
			return (1);
		data = data->next;
	}
	return (0);
}

int	ft_execute_chunk(t_data_chunk *chunk, char *envc[], int (*executer)(t_data **, int [2][2], char *[]), int is_child)
{
	t_data		*data;
	int			integers[2][2];
	int			res;

	data = chunk->chunk;
	ft_init_fd(integers[0]);
	ft_init_fd(integers[1]);
	while (data)
	{
		res = executer(&data, integers, envc);
		if (!res)
			return (0);
		if (res == -1)
			return (1);
	}
	ft_clean_collector(4);
	if (is_child)
	{
		if (!ft_get_exit())
			return (0);
	}
	return (1);
}

int	ft_add_parsing(t_data_chunk *chunc)
{
	t_data	*data;
	t_data	*befor;
	t_data	*after;

	if (!ft_get_new_data(&chunc->chunk))
		return (0);
	data = chunc->chunk;
	befor = NULL;
	while (data)
	{
		after = data->next;
		if (data->content && data->type != 4 && (data->content)[0] != '(')
		{
			if (!ft_apply_parsing(data, &befor, after, &chunc->chunk))
				return (0);
		}
		else
			befor = data;
		data = data->next;
	}
	return (1);
}

int	ft_execute_chunks(void)
{
	char			**arge;
	long			result;
	t_data_chunk	*chunks;


	chunks = (ft_get_collector())->chunks;
	while (chunks)
	{
		ft_stol_ptr(ft_get_value(*ft_envirement(), "?"), &result);
		if (chunks->type == -1 || (!chunks->type && result) || (chunks->type && !result))
		{
			result = ft_open_herdocs(chunks->chunk);
			if (!result)
				return (0);
			if (result == 2)
				return (ft_addcopy_to_env("?", "130", 0));
			arge = ft_get_argenv(*ft_envirement());
			if (!arge)
				return (0);
			if (!ft_add_parsing(chunks))
				return (ft_free_str(arge), 0);
			ft_get_collector()->get_us = !ft_has_pipe(chunks->chunk);
			if (ft_choose_method(chunks->chunk))
				result = ft_execute_chunk(chunks, arge, ft_execute_b, 0);
			else
				result = ft_execute_chunk(chunks, arge, ft_execute_a, 1);
			ft_free_str(arge);
			if (!result)
				return (0);
			if (g_trigger > 128)
				return (1);
		}
		chunks = chunks->next;
	}
	return (1);
}
