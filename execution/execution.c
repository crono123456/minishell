#include "execution.h"

extern int	g_trigger;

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

int	ft_execute_in_shell(t_data **data, int integers[2][2], char *envc[])
{
	t_command	command;
	int			exit_status;

	if (!ft_openio(integers[0], *data))
			return (0);
	if (!ft_get_to_pipe(&command, data, ft_get_value(*ft_envirement(), "PATH"), envc))
		return (0);
	ft_set_command_io(&command, integers[0][0], integers[0][1], -1);
	if (!ft_get_backup(integers[1]))
		return (0);
	if (!ft_redirect(integers[0][0], 0) || !ft_redirect(integers[0][1], 1))
		return (close(integers[0][0]), close(integers[0][1]), 0);
	exit_status = ft_execute_built_in(command.name, command.argv, 0);
	free(command.name), free(command.argv);
	if (!ft_reset_io(integers[1]))
		return (0);
	if (exit_status == -1)
		return (0);
	if (!ft_exit_status(exit_status))
		return (0);
	return (1);
}

int	ft_execute_in_chp(t_data **data, int integers[2][2], char *envc[])
{
	t_command	command;

	if (!ft_openio(integers[0], *data))
			return (0);
	if (integers[0][0] == -1)
		return (-1);
	if (!ft_get_to_pipe(&command, data, ft_get_value(*ft_envirement(), "PATH"), envc))
		return (0);
	if ((*data) && (*data)->type == 7)
	{
		if (pipe(integers[1]) == -1)
			return (0);
		(*data) = (*data)->next;
	}
	if (integers[0][1] == -2 && integers[1][1] != -2)
		integers[0][1] = integers[1][1];
	ft_set_command_io(&command, integers[0][0], integers[0][1], integers[1][0]);
	if (!ft_execute_in_child(command))
		return (0);
	if (integers[1][0] != -2)
		integers[0][0] = integers[1][0];
	return (ft_init_fd(integers[1]), integers[0][1] = -2, 1);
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

int	ft_process_chunc(t_data_chunk *chunks)
{
	char	**arge;
	long	result;

	result = ft_open_herdocs(chunks->chunk);
	if (!result)
		return (0);
	if (result == 2)
		return (ft_addcopy_to_env("?", "130", 0) * 2);
	arge = ft_get_argenv(*ft_envirement());
	if (!arge)
		return (0);
	if (!ft_add_parsing(chunks))
		return (ft_free_str(arge), 0);
	ft_get_collector()->get_us = !ft_has_pipe(chunks->chunk);
	if (ft_choose_method(chunks->chunk))
		result = ft_execute_chunk(chunks, arge, ft_execute_in_shell, 0);
	else
		result = ft_execute_chunk(chunks, arge, ft_execute_in_chp, 1);
	ft_free_str(arge);
	if (!result)
		return (0);
	if (g_trigger > 128)
		return (2);
	return (1);
}

int	ft_execute_chunks(void)
{
	long			result;
	t_data_chunk	*chunks;


	chunks = (ft_get_collector())->chunks;
	while (chunks)
	{
		ft_stol_ptr(ft_get_value(*ft_envirement(), "?"), &result);
		if (chunks->type == -1 || (!chunks->type && result) || (chunks->type && !result))
		{
			result = ft_process_chunc(chunks);
			if (!result)
				return (0);
			if (result == 2)
				return (1);
		}
		chunks = chunks->next;
	}
	return (1);
}
