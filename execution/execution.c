#include "execution.h"

int	ft_convert_to_chuncs(t_data *data, t_data_chunc **chuncs)
{
	t_data			*start;
	t_data			*end;
	int				type;

	type = -1;
	start = data;
	while (data->next)
	{
		if (data->next && ((data->next)->type == 8 || (data->next)->type == 10))
		{
			end = data;
			data = data->next;
			if (!ft_addchunc(chuncs, start, end, type))
			return (0);
			start = data->next;
			type = data->type - 8;
		}
		data = data->next;
	}
	end = data;
	data = data->next;
	if (!ft_addchunc(chuncs, start, end, type))
		return (0);
	return (1);
}

int	ft_openin(char *file, int isdoc, int *in, int **hd)
{
	int		fd;

	if (*in >= 0)
		close(*in);
	if (isdoc)
	{
		*in = **hd;
		**hd = -2;
		*hd += 1;
	}
	else
		fd = open(file, O_RDONLY);
	if (fd == -1)
		ft_printf(2, "minishell: %s: No such file or directory\n", file);
	return (*in = fd, 1);
}

int	ft_openout(char *file, int isappend, int *out)
{
	if (*out >= 0)
		close(*out);
	if (isappend)
		*out = open(file, O_WRONLY | O_CREAT | O_APPEND,
				S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
	else
		*out = open(file, O_WRONLY | O_CREAT | O_TRUNC,
				S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
	if (*out == -1)
		ft_printf(2, "minishell: %s: No such file or directory\n", file);
	return (1);
}

void	ft_free_int(int *array)
{
	size_t	i;

	i = 0;
	if (!array)
		return ;
	while (array[i] != -1)
	{
		if (array[i] >= 0)
			close(array[i]);
		i++;
	}
	free(array);
}

int	ft_openio(int io[2], int *hd, t_data *data)
{
	int res;
	size_t	i;

	res = 1;
	while (data && data->type != 7)
	{
		if (data->type == 4)
			res = ft_openin(data->content, data->type - 3, &io[0], &hd);
		else if (data->type == 3)
			res = ft_openin(data->content, data->type - 3, &io[0], &hd);
		else if (data->type == 5 || data->type == 6)
			res = ft_openout(data->content, data->type - 5, &io[1]);
		if (!res)
			return (0);
		data = data->next;
	}
	return (1);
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

int	ft_is_built_in(char *cmd)
{
	return (!ft_strcmp_str(cmd, "echo", 5)
		|| !ft_strcmp_str(cmd, "cd", 3)
		|| !ft_strcmp_str(cmd, "pwd", 4)
		|| !ft_strcmp_str(cmd, "export", 7)
		|| !ft_strcmp_str(cmd, "unset", 6)
		|| !ft_strcmp_str(cmd, "env", 4)
		|| !ft_strcmp_str(cmd, "exit", 5));
}

int	ft_checkcmd(char	*cmd, char **path, char **result)
{
	int		i;
	char	*tmp;

	if (!ft_strcmp_str(cmd, "./", 2) || cmd[0] == '/' || ft_is_built_in(cmd))
	{
		tmp = ft_strdup_str(cmd, ft_strlen_str(cmd, 0));
		if (!tmp)
			return (0);
		return (*result = tmp, 1);
	}
	i = 0;
	while (path && path[i])
	{
		tmp = ft_strjoin_str(path[i], cmd, ft_strlen_str(path[i], 0), ft_strlen_str(cmd, 0));
		if (!tmp)
			return (0);
		if (access(tmp, X_OK) == 0)
			return (*result = tmp, 1);
		free(tmp);
		i++;
	}
	*result = NULL;
	return (1);
}

int	ft_get_to_pipe(t_command *command, t_data **data, char	*p, char **env)
{
	char	**argv;
	char	*name;
	char	**path;

	if (!ft_get_argv(data, &argv))
		return (0);
	path = NULL;
	if (argv && p)
	{
		path = ft_split_str(p, ':', "/");
		if (!path)
			return (free(argv), 1);
	}
	name = NULL;
	if (argv && !ft_checkcmd(argv[0], path, &name))
		return (ft_free_str(path), free(argv), 0);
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

int	ft_execute_cmd(t_command command)
{
	int	pid;

	pid = fork();
	if (pid == -1)
		return (0);
	if (pid == 0)
	{
		close(command.to_close);
		if (command.in == -1 || command.out == -1)
			(close(command.in), close(command.out), ft_clean_command(command), exit(1));
		if (!ft_redirect(command.in, 0) || !ft_redirect(command.out, 1))
			(close(command.in), close(command.out), ft_clean_command(command), exit(1));
		if (!command.argv)
			(ft_clean_command(command), exit(0));
		if (!command.name)
			(ft_printf(2, "minishell: %s: command not found\n", ((command.argv)[0])), exit(127));
		if (execve(command.name, command.argv, command.env) == -1)
			(ft_printf(2, "minishell: %s: no such file or directory\n", (command.argv)[0]), ft_clean_command(command), exit(127));
	}
	else
	{
		close(command.in);
		close(command.out);
		free(command.name);
		free(command.argv);
	}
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

int	ft_open_herdoc(t_data *data, int **hd, t_table	*env)
{
	size_t	size;

	size = ft_herdoclen(data);
	if (!size)
		return ((*hd)[0] = -1, 1);
	else
	{
		*hd = malloc((size + 1) * sizeof(int));
		if (!*hd)
			return (0);
	}
	size = 0;
	while (data)
	{
		if (data->type == 4)
		{
			if (!ft_here_doc(data->content, &(*hd)[size], env))
				return (ft_free_int(*hd), 0);
			size++;
		}
		data = data->next;
	}
	return ((*hd)[size] = -1, 1);
}

int	ft_execute_chunc(t_data_chunc *chunc, t_table *env, char *envc[])
{
	t_data		*data;
	t_command	command;
	int			hd[17];
	int			io[2];
	int			p[2];

	data = chunc->chunc;
	ft_init_fd(io);
	ft_init_fd(p);
	if (!ft_open_herdoc(data, &hd, env))
		return (0);
	while (data)
	{
		if (!ft_openio(io, hd, data))
			return (free(hd), 0);
		if (!ft_get_to_pipe(&command, &data, ft_get_value(env, "PATH"), envc))
			return (0);
		if (data && data->type == 7)
		{
			if (pipe(p) == -1)
				return (0);
			data = data->next;
		}
		if (io[1] == -2 && p[1] != -2)
			io[1] = p[1];
		ft_set_command_io(&command, io[0], io[1], p[0]);
		if (!ft_execute_cmd(command))
			return (0);
		if (p[0] != -2)
			io[0] = p[0];
		ft_init_fd(p);
		io[1] = -2;
	}
	return (1);
}

int	ft_get_exit(t_table **env)
{
	int		i;
	int		rtn;
	int		result;
	char	str[4];
	
	i = 0;
	rtn = wait(&i);
	while (rtn != -1)
	{
		if (WIFEXITED(i))
		{
			result = WEXITSTATUS(i);
			ft_itoa(result, str, ft_nbrlen(result));
			if (!ft_addcopy_to_env(env, "?", str, 0))
				return (0);
		}
		rtn = wait(&i);
	}
	return (1);
}

int	ft_execute_chuncs(t_data_chunc *chunks, t_table **env)
{
	char	**arge;
	int		result;

	while (chunks)
	{
		result = ft_atol(ft_get_value(*env, "?"));
		if (chunks->type == -1 || (!chunks->type && result) || (chunks->type && !result))
		{
			arge = ft_get_argenv(*env);
			if (!arge)
				return (0);
			if (!ft_execute_chunc(chunks, *env, arge))
				return (ft_free_str(arge), 0);
			if (!ft_get_exit(env))
				return (ft_free_str(arge), 0);
			ft_free_str(arge);
		}
		chunks = chunks->next;
	}
	return (1);
}
