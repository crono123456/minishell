/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 17:37:29 by ebabkran          #+#    #+#             */
/*   Updated: 2025/02/26 16:54:52 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	ft_putstr(int fd, char *str)
{
	write(fd, str, ft_strlen(str, 0));
}

void	ft_printf(int fd, char *format, ...)
{
	va_list	l;

	va_start(l, format);
	while (*format)
	{
		if (*format == '%' && *(format + 1) == 's')
		{
			format++;
			ft_putstr(fd, va_arg(l, char *));
		}
		else
			write(fd, format, 1);
		format++;
	}
	va_end(l);
}
