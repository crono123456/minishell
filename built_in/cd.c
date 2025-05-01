/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:35:33 by osouadi           #+#    #+#             */
/*   Updated: 2025/05/01 13:08:10 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

static int	ft_setoldpwd(t_table *pwd)
{
	t_table	*oldpwd;
	char	*pwd_str;
	int		visibility;

	pwd_str = "";
	if (pwd)
		pwd_str = pwd->value;
	oldpwd = ft_getrow(*ft_envirement(), "OLDPWD");
	visibility = 2;
	if (oldpwd && !pwd_str[0])
		visibility = oldpwd->visibility;
	if (visibility != 1 && !ft_addcopy_to_env("OLDPWD", pwd_str, visibility))
		return (0);
	return (1);
}

static int	ft_get_return(char *ndir, char *pwd, char *arv)
{
	t_table	*tmp;
	int		dir;

	dir = chdir(ndir);
	if (dir == -1)
		return (ft_printf(2, "cd: no such file or directory: %s\n", &arv), 0);
	tmp = ft_getrow(*ft_envirement(), "PWD");
	if (!ft_setoldpwd(tmp))
		return (0);
	if (!getcwd(pwd, PATH_MAX))
		return (ft_printf(2, "cd: error retrieving current directory: getcwd: \
cannot access parent directories: No such file or directory\n", NULL), 0);
	if (!tmp && !ft_addcopy_to_env("PWD", pwd, 0))
		return (0);
	else if (tmp && !ft_addcopy_to_env("PWD", pwd, tmp->visibility))
		return (0);
	return (1);
}

int	ft_cd(char **arv)
{
	char	*ndir;
	char	pwd[PATH_MAX];
	t_table	*item;

	item = *ft_envirement();
	if (!arv[1])
	{
		ndir = ft_get_value(item, "HOME");
		if (!ndir)
			return (ft_printf(2, "bash: cd: HOME not set\n", NULL), 1);
	}
	else if (!ft_strcmp_str(arv[1], "-", 2))
	{
		ndir = ft_get_value(item, "OLDPWD");
		if (!ndir)
			return (ft_printf(2, "bash: cd: OLDPWD not set\n", NULL), 1);
		ft_printf(1, "%s\n", &ndir);
	}
	else
		ndir = arv[1];
	if (!ndir[0])
		ndir = ".";
	if (ft_get_return(ndir, pwd, arv[1]))
		return (0);
	return (1);
}
