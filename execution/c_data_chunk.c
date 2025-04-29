/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_data_chunk.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:49:02 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/29 15:09:51 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

void	ft_destroy_chunks(t_data_chunk **chunks)
{
	t_data_chunk	*tmp;

	while (*chunks)
	{
		tmp = (*chunks)->next;
		free((*chunks));
		(*chunks) = tmp;
	}
}

static t_data_chunk	*ft_init_chunk(t_data *start, t_data *finish, int type)
{
	t_data_chunk	*chunk;

	chunk = malloc(sizeof(t_data_chunk));
	if (!chunk)
		return (NULL);
	chunk->chunk = start;
	finish->next = NULL;
	chunk->next = NULL;
	chunk->type = type;
	return (chunk);
}

int	ft_addchunk(t_data_chunk **chunks, t_data *start, t_data *finish, int type)
{
	t_data_chunk	*chunk;
	t_data_chunk	*tmp;

	chunk = ft_init_chunk(start, finish, type);
	if (!chunk)
		return (0);
	if (!*chunks)
		return (*chunks = chunk, 1);
	tmp = *chunks;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = chunk;
	return (1);
}
