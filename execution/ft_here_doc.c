/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_here_doc.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:37 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 14:49:38 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

extern int	g_trigger;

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
				return (ft_free_heredoc(1), 0);
			if (result == 130)
				return (ft_free_heredoc(1),
					ft_addcopy_to_env("?", "130", 0) * 2);
			i++;
		}
		data = data->next;
	}
	return (hd[i] = -1, 1);
}

int	ft_open_tmp_file(int fd[2], char **tmp, size_t i)
{
	char	number[11];
	size_t	size;

	size = ft_nbrlen(i + 1);
	ft_itoa(i + 1, number, size);
	*tmp = ft_strjoin_str("/tmp/minishell_heredoc", number, 22, size);
	if (!*tmp)
		return (0);
	fd[1] = open(*tmp, O_RDWR | O_CREAT | O_TRUNC, 0644);
	if (fd[1] == -1)
		return (free(*tmp), *tmp = NULL, 0);
	fd[0] = open(*tmp, O_RDONLY);
	if (fd[0] == -1)
		return (close(fd[1]), free(*tmp), *tmp = NULL, 0);
	return (1);
}

int	ft_hd_child(int fd, int *in, char *limitter, int expand)
{
	char	*line;

	*in = -2;
	ft_clean_collector(3);
	rl_catch_signals = 1;
	g_trigger = -3;
	line = readline("> ");
	while (line && ft_strcmp_str(line, limitter, ft_strlen_str(line, 0) + 1))
	{
		if (!ft_write_and_expand(*ft_envirement(), fd, line, expand))
			return (free(line), close(fd), ft_destroytable(ft_envirement()),
				ft_get_collector()->delete_hd = 0,
				ft_clean_collector(7), rl_clear_history(), 1);
		free(line);
		line = readline("> ");
	}
	(close(fd), ft_destroytable(ft_envirement()),
		ft_get_collector()->delete_hd = 0,
		ft_clean_collector(7), rl_clear_history());
	if (g_trigger == 130)
		return (ft_get_all(NULL, 0, 1), 130);
	if (!line)
		ft_printf(2, "minishell: warning: here\
document delimited by end-of-file (wanted `%s')\n", &limitter);
	return (ft_get_all(NULL, 0, 1), 0);
}

int	ft_here_doc(char *limitter, int *in, char **tmp, size_t i)
{
	int		fd[2];
	int		expand;
	int		pid;
	int		result;

	expand = ft_remove_quotes(&limitter);
	if (expand == -1)
		return (*in = -1, 0);
	if (!ft_open_tmp_file(fd, tmp, i))
		return (*in = -1, 0);
	pid = fork();
	if (pid == -1)
		return (close(fd[0]), close(fd[1]), *in = -1, 0);
	if (pid == 0)
	{
		(close(fd[0]), result = ft_hd_child(fd[1], in, limitter, expand));
		exit(result);
	}
	wait(&result);
	result = WEXITSTATUS(result);
	if (result == 130)
		return (close(fd[0]), close(fd[1]), *in = -2, result);
	return (close(fd[1]), *in = fd[0], 1);
}
