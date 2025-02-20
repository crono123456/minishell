#include "minishell.h"

t_athers	*ft_get_last(t_athers *athers)
{
	if (!athers)
		return (0);
	while (athers)
	{
		if (!athers->next)
			break ;
		athers = athers->next;
	}
	return (athers);
}

t_athers	*ft_add_list_back(t_athers **head, t_athers *new)
{
	t_athers    *last;

	if (!new || !head)
		return (0);
	last = *head;
	if (last)
	{
		last = ft_get_last(*head);
		last->next = new;
	}
	else
		*head = new;
	return (*head);
}
