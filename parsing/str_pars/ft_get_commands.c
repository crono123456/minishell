/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_get_commands.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 18:05:23 by osouadi           #+#    #+#             */
/*   Updated: 2025/03/02 18:05:25 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "str_pars.h"

static int	ft_get_from_position(char *text, t_others **others, char chr)
{
	int		j;

	j = 1;
	while (text[(*others)->i] && !ft_space(text[(*others)->i])
		&& !ft_other_token(text[(*others)->i]))
	{
		if (ft_get_position(&text[(*others)->i], (*others)->c, 0) == -1
			&& ((*others)->c != '\'' && (*others)->c != '"'))
			return (ft_print_errors("4", 1), ft_get_all(0, 0, 1), -1);
		chr = ft_get_qout(text[(*others)->i]);
		if (text[(*others)->i] == '$')
		{
			chr = ft_check_chr(text, others, chr);
			if (chr != 0 && chr == (*others)->c)
				chr = ft_get_char_rv((*others)->c);
		}
		j = ft_get_chr(chr, others, text, 1);
		if (j == 2)
			return (2);
		if (j != 1)
			return (j);
		(*others)->i++;
	}
	return (j);
}

static int	ft_separate_with_char(t_others **others
		, t_data **data, char *text, int j)
{
	int		s;

	s = 0;
	if (ft_separate_with_char_help(others, text, *data) == -1)
		return (-1);
	s = ft_get_from_position(text, others, 0);
	if (s == 2)
		return (1);
	else if (s == -1)
		return (ft_print_errors("5", 1), -1);
	j = ft_get_s(text, others, 1);
	if (j != 1 && j != 4)
		return (j);
	if ((*others)->string)
		(*others)->str = ft_strjoin((*others)->string,
				(*others)->str, 0, 0);
	return (ft_separate_env((*others)->str, data, others, 0), 1);
	return (1);
}

static int	ft_separate(char *text, t_data **data, t_others **others)
{
	int	n;

	n = 0;
	while (text[(*others)->i])
	{
		if (text[(*others)->i] && !ft_get_qout(text[(*others)->i]))
		{
			n = ft_get(others, text, data, 0);
			if (n != 1)
				return (n);
		}
		else if (text[(*others)->i] && ft_get_qout(text[(*others)->i]))
		{
			n = ft_separate_with_char(others, data, text, 0);
			if (n != 1)
				return (n);
			(*others)->first = -1;
		}
	}
	return (1);
}

int	ft_get_comands(char *text, t_data **data, t_table **item, t_others **others)
{
	int			n;
	t_data		*first;

	*data = 0;
	if (text == 0)
		return (0);
	if (!ft_get_all((void **)others, sizeof(t_others), 0))
		return (0);
	ft_init(others, item);
	n = ft_separate(text, data, others);
	if (n != 1)
		return (n);
	first = *data;
	while (first)
	{
		printf("[%s]--> %d\n", first->content, first->type);
		if (!ft_strcmp_str(first->content, "echo", ft_strlen("echo")))
			ft_echo(data);
		first = first->next;
		if (first == 0)
			break ;
	}
	return (1);
}
