/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_name.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 21:27:43 by osouadi           #+#    #+#             */
/*   Updated: 2025/03/22 16:04:22 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

size_t	ft_get_start(char *str, size_t len)
{
	while (str[len] && str[len--] != '/');
	return (len + 2);
}

char	*ft_name(char *str, char *dest, int i, int j)
{
	char	*text;
	size_t	len;
	size_t	start;

	len = ft_strlen(str);
	start = ft_get_start(str, len - 1);
	ft_get_all((void **)&text, (ft_strlen(dest) + 1), 0);
	if (!text)
		return (0);
	while (str[start])
	{
		text[i] = str[start++];
		i++;
	}
	while (dest[j])
	{
		text[i] = dest[j];
		i++;
		j++;
	}
	text[i] = 0;
	return (text);
}
