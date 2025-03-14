#include "minishell.h"

// static size_t	ft_getlen(char *line, char *file)
// {
// 	size_t	i;
// 	size_t	j;

// 	i = ft_strlen(line, '\n');
// 	j = ft_strlen(file, 0);
// 	if (i >= j)
// 		return (i);
// 	return (j);
// }

// // int	ft_putenv(char *line, int fd)
// // {

// // }

// void	ft_write_and_apply(char *line, int fd)
// {
// 	size_t	i;
// 	size_t	c;
// 	int		skip;

// 	i = 0;
// 	c = 0;
// 	while (line[i])
// 	{
// 		if (line[i] == '$')
// 		{
// 			write(fd, &line[c], i - c);
// 			// skip = ft_printenv()
// 			i++;
// 			c = i;
// 		}
// 		else
// 			i++;
// 	}
// 	if (i != c)
// 		write(fd, &line[c], i - c);
// }

// void	ft_getin(char *file, int isdoc, int *in)
// {
// 	int		fd[2];
// 	char	*line;

// 	if (*in != 0)
// 		close(*in);
// 	if (isdoc)
// 	{
// 		if (pipe(fd) == -1)
// 			return ((void)(*in = -2));
// 		write(1, "> ", 2);
// 		if (!ft_get_next_line(0, &line))
// 			return (close(fd[0]), close(fd[1]), (void)(*in = -2));
// 		while (line && ft_strcmp(line, file, ft_getlen(line, file)))
// 		{
// 			ft_write_and_apply(line, fd[1]);
// 			free(line);
// 			write(1, "> ", 2);
// 			if (!ft_get_next_line(0, &line))
// 				return (close(fd[0]), close(fd[1]), (void)(*in = -2));
// 		}
// 		(free(line), close(fd[1]));
// 	}
// 	else
// 		fd[0] = open(file, O_RDONLY);
// 	*in = fd[0];
// }

// void	ft_getout(char *file, int isappend, int *out)
// {
// 	if (*out != 1)
// 		close(*out);
// 	if (isappend)
// 		*out = open(file, O_WRONLY | O_CREAT | O_APPEND,
// 				S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
// 	else
// 		*out = open(file, O_WRONLY | O_CREAT | O_TRUNC,
// 				S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
// }

// t_data	*ft_exectetoender(t_data *prompt, int *in, int *out)
// {
// 	int	work;

// 	work = 1;
// 	while (prompt && prompt->type < 5)
// 	{
// 		if (work && prompt->type == 1 || prompt->type == 2)
// 			ft_getin(prompt->content, prompt->type - 1, in);
// 		else if (work && prompt->type == 3 || prompt->type == 4)
// 			ft_getout(prompt->content, prompt->type - 3, out);
// 		if (*in == -1)
// 			work = 0;
// 		prompt = prompt->next;
// 	}
// 	return (prompt);
// }

// size_t	ft_getargc(t_data *prompt)
// {
// 	size_t	i;

// 	i = 0;
// 	while (prompt && prompt->type < 5)
// 	{
// 		if (prompt->type == 0)
// 			i++;
// 		prompt = prompt->next;
// 	}
// 	return (i);
// }

// int	ft_checkcmd(char	*cmd, char **path, char **result)
// {
// 	int		i;
// 	char	*tmp;

// 	if (!ft_strcmp(cmd, "./", 2))
// 		return (*result = cmd, 1);
// 	i = 0;
// 	while (path[i])
// 	{
// 		tmp = ft_strjoin(path[i], cmd, ft_strlen(cmd, 0));
// 		if (!tmp)
// 			return (0);
// 		if (access(tmp, X_OK) == 0)
// 			return (*result = tmp, 1);
// 		free(tmp);
// 		i++;
// 	}
// 	*result = cmd;
// 	return (1);
// }

// char **ft_getcmd(t_data *prompt, size_t size, t_table *env)
// {
// 	char	**cmds;
// 	size_t	i;
// 	char	**path;

// 	cmds = malloc((size + 2) * sizeof(char *));
// 	if (!cmds)
// 		return (NULL);
// 	path = ft_split(ft_get_value(env, "PATH"), ':', "/");
// 	i = 0;
// 	while (i < size)
// 	{
// 		if (prompt->type == 0)
// 		{
// 			if (i == 0)
// 				ft_checkcmd(prompt->content, path, &cmds[i]);
// 			cmds[i + 1] = prompt->content;
// 			i++;
// 		}
// 		prompt = prompt->next;
// 	}
// 	cmds[i + 1] = NULL;
// 	return (cmds);
// }

// int	ft_same_file(int fd1, int fd2) {
// 	struct stat	stat1;
// 	struct stat	stat2;
// 	if(fstat(fd1, &stat1) < 0)
// 		return -1;
// 	if(fstat(fd2, &stat2) < 0)
// 		return -1;
// 	return (stat1.st_dev == stat2.st_dev) && (stat1.st_ino == stat2.st_ino);
// }

// int	ft_redirect(int new_fd, int og_fd)
// {
// 	int	check;

// 	check = ft_same_file(new_fd, og_fd);
// 	if (check == -1)
// 		return (0);
// 	else if (check)
// 		return (1);
// 	if (dup2(new_fd, og_fd) == -1)
// 		return (0);
// 	close(new_fd);
// 	return (1);
// }

// int	ft_executecmd(char *argv[], int std_in, int std_out, int to_close)
// {
// 	int	pid;

// 	pid = fork();
// 	if (pid == -1)
// 		return (0);
// 	if (pid == 0)
// 	{
// 		if (!ft_redirect(std_in, 0) || !ft_redirect(std_out, 1))
// 			exit(1);
// 		close(to_close);
// 		if (execve(argv[0], argv + 1, NULL) == -1)
// 			(ft_printf(2, "./pipex: %s: command not found\n", argv[0]),
// 				exit(1));
// 	}
// 	else
// 	{
// 		close(std_in);
// 		close(std_out);
// 		return (1);
// 	}
// 	return (1);
// }	

// void	ft_executeprompt(t_data *prompt, t_table **env)
// {
// 	int		in;
// 	int		out;
// 	int		p[2];
// 	t_data	*res;
// 	char	**cmd;

// 	in = 0;
// 	out = 1;
// 	cmd = NULL;
// 	while (prompt)
// 	{
// 		res = ft_exectetoender(prompt, &in, &out);
// 		if (res && res->type == 5)
// 		{
// 			pipe(p);
// 			if (out == 1)
// 				out = p[1];
// 			else
// 				close(p[1]);
// 		}
// 		cmd = ft_getcmd(prompt, ft_getargc(prompt), *env);
// 		ft_executecmd(cmd, in, out, p[0]);
// 		in = p[0];
// 		out = 1;
// 		if (res)
// 			prompt = res->next;
// 		else
// 			prompt = res;
// 	}
// 	while (wait(NULL) > 0);
// }

int	main(int n, char *args[], char *v[])
{
	t_table	*env;
	t_data	data[5];
	char	**s;

	env = ft_get_envirement(v);
	if (!ft_adddefault(&env, args[0]))
		return (ft_destroytable(env), 1);
	ft_printenv(env);
	// data[0].next = &data[1];
	// data[0].content = "a";
	// data[0].type = 2;
	// data[1].next = &data[2];
	// data[1].content = "cat";
	// data[1].type = 0;
	// data[2].next = &data[3];
	// data[2].content = "|";
	// data[2].type = 5;
	// data[3].next = &data[4];
	// data[3].content = "cat";
	// data[3].type = 0;
	// data[4].next = NULL;
	// data[4].content = "/dev/stdout";
	// data[4].type = 4;
	// ft_executeprompt(data, &env);
}
