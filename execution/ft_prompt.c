/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_prompt.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:45 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/29 15:22:55 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static int	ft_getcwd(char cwd[PATH_MAX])
{
	char	dir[PATH_MAX];
	size_t	size;
	size_t	i;

	if (!getcwd(dir, PATH_MAX))
		return (ft_printf(2,
				"cd: error retrieving current directory:\
 getcwd: cannot access parent directories: No such file\
 or directory\n", NULL), ft_strcpy(cwd, "\\W", 2), 1);
	size = ft_strlen_str(dir, 0);
	if (size != 1)
	{
		while (dir[size - 1] != '/')
			size--;
	}
	else
		size = 0;
	i = 0;
	while (dir[size + i])
	{
		cwd[i] = dir[size + i];
		i++;
	}
	cwd[i] = 0;
	return (1);
}

static int	ft_setup_pso(char prompt[PATH_MAX], size_t *i)
{
	char	*home;
	size_t	size;
	char	dir[PATH_MAX];

	if (!ft_getcwd(dir))
		return (0);
	home = ft_get_value(*ft_envirement(), "HOME");
	if (home)
	{
		size = ft_strlen_str(home, 0);
		if (size != 1)
		{
			while (home[size - 1] != '/')
				size--;
		}
		else
			size = 0;
		if (!ft_strcmp_str(dir, &home[size], ft_strlen_str(home, 0) + 1))
			ft_strcpy(dir, "~", 1);
	}
	size = ft_strlen_str(dir, 0);
	ft_strcpy(&prompt[*i], dir, size);
	*i += size;
	return (1);
}

int	ft_treat_ps(char *data, char *prompt)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (data[i])
	{
		if (data[i] == '\\' && data[i + 1] == 'W')
		{
			if (!ft_setup_pso(prompt, &j))
				return (0);
			i++;
		}
		else
		{
			prompt[j] = data[i];
			j++;
		}
		i++;
	}
	prompt[j] = 0;
	return (1);
}
