/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_new_data_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osouadi <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 15:31:13 by osouadi           #+#    #+#             */
/*   Updated: 2025/04/23 15:31:15 by osouadi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../parsing.h"

int	ft_other_returns(t_data **l, int n, char *content)
{
	int	i;

	i = 0;
	if (!n)
		return (0);
	else if (n == 5)
		(*l)->content = NULL;
	if (n != 1 && ((*l)->type == 5 || (*l)->type == 6 || (*l)->type == 3))
		return (ft_printf(2, "bash: %s: ambiguous redirect\n", &content), 1);
	if (ft_space_in((*l)->content, 0, '"'))
	{
		while (n != 5 && (*l)->content[i] && (*l)->type != 0)
		{
			if (ft_space((*l)->content[i]))
			{
				(*l)->content = NULL;
				ft_printf(2, "bash: %s: ambiguous redirect\n", &content);
				return (1);
			}
			i++;
		}
	}
	return (1);
}

int	ft_applay_separate(t_data *data, int *n)
{
	t_data	*head;

	head = data;
	while (head)
	{
		if (head->type == 0)
			break ;
		head = head->next;
	}
	if (head && head->content != 0)
	{
		if ((*n != 2 && !ft_strcmp_str("export",
					head->content, ft_strlen(head->content))))
			*n = 3;
	}
	return (1);
}
