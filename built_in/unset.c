/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:52:20 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 14:52:21 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "built_in.h"

int	ft_unset(char **argv)
{
	size_t	i;

	i = 1;
	while (argv[i])
	{
		ft_removerow(ft_envirement(), argv[i]);
		i++;
	}
	return (0);
}
