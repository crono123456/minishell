/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit_status.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:31 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 18:19:33 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

extern int	g_trigger;

char	*ft_get_tmp_file_name(void)
{
	char	number[11];
	char	*tmp;
	size_t	i;
	size_t	size;

	i = 0;
	while (i < 2147483647)
	{
		size = ft_nbrlen(i + 1);
		ft_itoa(i + 1, number, size);
		tmp = ft_strjoin_str("/tmp/minishell_heredoc", number, 22, size);
		if (!tmp)
			return (0);
		if (access(tmp, F_OK) == -1)
			return (tmp);
		free(tmp);
		i++;
	}
	return (NULL);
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
			break ;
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

int	ft_exit_status(int status)
{
	char	sts[4];

	ft_itoa(status, sts, ft_nbrlen(status));
	if (!ft_addcopy_to_env("?", sts, 0))
		return (0);
	return (1);
}
