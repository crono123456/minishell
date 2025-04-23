/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_separate_env.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:30:32 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:30:35 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

static void	ft_get_end(size_t *first, size_t *i, char *rtn, char c)
{
	size_t	position;

	position = 0;
	*first = *i;
	while (rtn[(*i)] && !ft_space(rtn[(*i)]))
	{
		c = ft_get_qout(rtn[(*i)]);
		if (c != '\0')
		{
			++(*i);
			position = ft_get_position(&rtn[*i], c, *i, rtn);
			while (rtn[(*i)] && position > 0)
			{
				(*i)++;
				position--;
			}
		}
		if (!rtn[(*i)])
			break ;
		(*i)++;
	}
}

static int	ft_fill_dest(char *str, int size, char c)
{
	int	i;
	int	l;
	int	j;

	i = 0;
	l = 0;
	j = 0;
	while (str[i] && i < size)
	{
		while (str[i + l] && str[i + l] == '$' && j == 0 && c != 0)
		{
			if (str[i + l] == c)
			{
				break ;
				j++;
			}
			l++;
		}
		if (str[i + l] == c)
			j++;
		i++;
	}
	return (l);
}

static int	ft_get_l(char *str, size_t *j, char c)
{
	size_t	i;
	size_t	l;

	i = 0;
	l = 0;
	while (str[i + l] && str[i + l] == '$' && *j == 0 && c != 0)
	{
		if (str[i + l] == c)
		{
			(*j)++;
			break ;
		}
		l++;
	}
	if (str[i + l] == c)
		(*j)++;
	else
	{
		if (l >= 1)
		{
			(*j)++;
			l -= 1;
		}
	}
	return (l);
}

char	*ft_strdup_e(char *str, size_t size, char c, size_t i)
{
	char	*dest;
	size_t	l;
	size_t	j;

	j = 0;
	l = ft_fill_dest(str, size, c);
	dest = 0;
	if (ft_get_all((void **)&dest, (size - l + 2), 0) == 0)
		return (0);
	l = 0;
	l += ft_skip_space(str);
	while (str[i + l] && i < size)
	{
		if (j == 0)
			l = ft_get_l(&str[i + l], &j, c);
		dest[i] = str[i + l];
		i++;
	}
	dest[i] = 0;
	return (dest);
}

int	ft_separate_env(char *rtn, t_data **data, t_others **others, size_t i)
{
	size_t	first;

	first = 0;
	while (rtn[i])
	{
		while (rtn[i] && ft_space(rtn[i]))
			i++;
		if (!ft_space(rtn[i]))
		{
			ft_get_end(&first, &i, rtn, 0);
			if (ft_get_str_env(&rtn[first], data, i - first, others) == 0)
				return (0);
			if (!rtn[i])
				return (1);
		}
		i++;
	}
	return (1);
}
