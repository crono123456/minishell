/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_execution_in_child_process.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:22 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 14:49:23 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

extern int	g_trigger;

int	ft_execute_cmd(t_command command,
		int (*exec)(const char *, char *const *, char *const *))
{
	if (command.to_close >= 0)
		close(command.to_close);
	if (command.in == -1 || command.out == -1)
		return (close(command.in),
			close(command.out), ft_clean_command(command), 1);
	if (!ft_redirect(command.in, 0) || !ft_redirect(command.out, 1))
		return (close(command.in),
			close(command.out), ft_clean_command(command), 1);
	if (!command.argv)
		return (ft_clean_command(command), 0);
	if (!command.name)
		return (g_trigger);
	if (exec(command.name, command.argv, command.env) == -1)
		return (ft_get_all(NULL, 0, 1), ft_get_collector()->delete_hd = 0,
			ft_clean_collector(7), ft_destroytable(ft_envirement()),
			ft_clean_command(command), g_trigger);
	return (1);
}

int	ft_execute_in_child(t_command command)
{
	int	pid;
	int	status;
	int	(*exec)(const char *,
			char *const *, char *const *);

	pid = fork();
	if (pid == -1)
		return (0);
	if (pid == 0)
	{
		exec = execve;
		if (command.is_built_in)
			exec = ft_execve_built_in_child;
		status = ft_execute_cmd(command, exec);
		exit(status);
	}
	if (command.in >= 0)
		close(command.in);
	if (command.out >= 0)
		close(command.out);
	(free(command.name), free(command.argv));
	if (!ft_add_new_child(&ft_get_collector()->child_processes, pid))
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
	if (!ft_get_to_pipe(&command, data,
			ft_get_value(*ft_envirement(), "PATH"), envc))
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
		else if (!first && data->type == 0
			&& (!ft_is_built_in(data->content)
				|| (data->content && (data->content)[0] == '(')))
			return (0);
		else if (!first && data->type == 0)
			first = data->content;
		data = data->next;
	}
	if (!first)
		return (0);
	return (1);
}
