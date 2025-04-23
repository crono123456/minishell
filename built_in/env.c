/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:52:02 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 14:52:03 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

int	ft_env(char **argv)
{
	if (argv[1])
		return (ft_printf(2, "%s: too many options\n", argv), 127);
	ft_printenv();
	return (0);
}
