/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 12:59:38 by ebabkran          #+#    #+#             */
/*   Updated: 2025/05/22 16:12:05 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

int	ft_change_dir(char *ndir)
{
	size_t	size;
	int		rtn;

	if (!ndir[0])
		ndir = ".";
	if (ft_strcmp_str(ndir, "..", 2))
		return (chdir(ndir));
	size = 2;
	while (ndir[size] == '/')
		size++;
	if (ndir[size] || !access(ndir, X_OK))
		return (chdir(ndir));
	ndir = ft_get_value(*ft_envirement(), "$PWD");
	size = ft_strlen_str(ndir, 0);
	while (ndir[size] != '/')
		size--;
	ndir = ft_strdup_str(ndir, size);
	if (!ndir)
		return (-1);
	rtn = chdir(ndir);
	free(ndir);
	return (rtn);
}

void	ft_print_cd_error(char *ndir)
{
	if (access(ndir, F_OK) == -1)
		ft_printf(2, "minishell: cd: %s: No such file or directory\n", &ndir);
	else if (access(ndir, X_OK) == -1)
		ft_printf(2, "minishell: cd: %s: Permission denied\n", &ndir);
}
