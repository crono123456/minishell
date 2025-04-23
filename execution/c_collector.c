/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   c_collector.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ebabkran <ebabkran@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/23 14:48:56 by ebabkran          #+#    #+#             */
/*   Updated: 2025/04/23 14:48:57 by ebabkran         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

t_collector	*ft_get_collector(void)
{
	static t_collector	collector = {NULL, NULL, {-1}, {NULL}, 0, 1};

	return (&collector);
}

void	ft_clean_collector(int degree)
{
	t_collector	*c;

	c = ft_get_collector();
	if (degree - 4 >= 0)
	{
		ft_free_heredoc(c->delete_hd);
		c->delete_hd = 1;
		degree -= 4;
	}
	if (degree - 2 >= 0)
	{
		ft_destroychildren(&c->child_processes);
		degree -= 2;
	}
	if (degree - 1 >= 0)
		ft_destroy_chunks(&c->chunks);
}
