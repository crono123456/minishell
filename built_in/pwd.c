/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:33:45 by osouadi           #+#    #+#             */
/*   Updated: 2025/05/01 20:17:20 by ebabkran         ###   ########.fr       */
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
