/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/06 13:32:21 by osouadi           #+#    #+#             */
/*   Updated: 2025/05/06 13:32:23 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

int	ft_pwd(void)
{
	char	buf[PATH_MAX];
	char	*a;
	char	*result;

	result = getcwd(buf, PATH_MAX);
	if (!result)
	{
		result = ft_get_value(*ft_envirement(), "$PWD");
		if (!result)
			return (ft_printf(2, "pwd: error retrieving current directory:\
 getcwd: cannot access parent directories: No such file \
 or directory\n", NULL), 1);
		a = result;
	}
	else
		a = buf;
	ft_printf(1, "%s\n", &a);
	return (0);
}
